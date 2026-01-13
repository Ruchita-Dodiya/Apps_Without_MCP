package com.example.jobscheduler.service;

import com.example.jobscheduler.entity.JobExecution;
import com.example.jobscheduler.model.JobStatus;
import com.example.jobscheduler.model.JobType;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.scheduling.annotation.Async;
import org.springframework.stereotype.Service;

import java.io.File;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.time.LocalDateTime;
import java.time.temporal.ChronoUnit;
import java.util.stream.Stream;

@Service
public class CleanupJobService {
    
    private static final Logger logger = LoggerFactory.getLogger(CleanupJobService.class);
    
    @Autowired
    private JobExecutionService jobExecutionService;
    
    @Value("${job.cleanup.retention-days:30}")
    private int retentionDays;
    
    /**
     * Execute cleanup job
     */
    @Async
    public void executeCleanupJob(Long jobExecutionId) {
        logger.info("Starting cleanup job execution: {}", jobExecutionId);
        
        try {
            // Update status to RUNNING
            jobExecutionService.updateJobStatus(jobExecutionId, JobStatus.RUNNING, null, null);
            
            int deletedFiles = 0;
            long deletedSize = 0;
            
            // Cleanup old temporary files
            Path tempDir = Paths.get(System.getProperty("java.io.tmpdir"));
            if (Files.exists(tempDir)) {
                LocalDateTime cutoffDate = LocalDateTime.now().minus(retentionDays, ChronoUnit.DAYS);
                
                try (Stream<Path> paths = Files.walk(tempDir)) {
                    deletedFiles = (int) paths
                        .filter(Files::isRegularFile)
                        .filter(path -> {
                            try {
                                LocalDateTime lastModified = LocalDateTime.ofInstant(
                                    Files.getLastModifiedTime(path).toInstant(),
                                    java.time.ZoneId.systemDefault()
                                );
                                return lastModified.isBefore(cutoffDate);
                            } catch (Exception e) {
                                return false;
                            }
                        })
                        .peek(path -> {
                            try {
                                deletedSize += Files.size(path);
                                Files.delete(path);
                                logger.debug("Deleted file: {}", path);
                            } catch (Exception e) {
                                logger.warn("Failed to delete file: {}", path, e);
                            }
                        })
                        .count();
                }
            }
            
            // Cleanup old job execution records
            // This would typically be done via a database query
            // For now, we'll just log it
            
            String result = String.format(
                "Cleanup completed: Deleted %d files, freed %d bytes",
                deletedFiles,
                deletedSize
            );
            
            logger.info("Cleanup job completed: {}", result);
            jobExecutionService.updateJobStatus(
                jobExecutionId,
                JobStatus.COMPLETED,
                result,
                null
            );
            
        } catch (Exception e) {
            logger.error("Cleanup job failed: {}", e.getMessage(), e);
            jobExecutionService.updateJobStatus(
                jobExecutionId,
                JobStatus.FAILED,
                null,
                "Cleanup job failed: " + e.getMessage()
            );
        }
    }
    
    /**
     * Execute cleanup job synchronously (for scheduled tasks)
     */
    public void executeScheduledCleanup() {
        logger.info("Executing scheduled cleanup job");
        JobExecution jobExecution = jobExecutionService.createJobExecution(
            JobType.CLEANUP,
            "SCHEDULER"
        );
        executeCleanupJob(jobExecution.getId());
    }
}
