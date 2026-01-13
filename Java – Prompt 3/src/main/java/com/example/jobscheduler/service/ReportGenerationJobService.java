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
import java.io.FileWriter;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;
import java.util.List;

@Service
public class ReportGenerationJobService {
    
    private static final Logger logger = LoggerFactory.getLogger(ReportGenerationJobService.class);
    
    @Autowired
    private JobExecutionService jobExecutionService;
    
    @Value("${job.report.output-directory:reports}")
    private String outputDirectory;
    
    /**
     * Execute report generation job
     */
    @Async
    public void executeReportGenerationJob(Long jobExecutionId, String parameters) {
        logger.info("Starting report generation job execution: {}", jobExecutionId);
        
        try {
            // Update status to RUNNING
            jobExecutionService.updateJobStatus(jobExecutionId, JobStatus.RUNNING, null, null);
            
            // Create output directory if it doesn't exist
            Path reportDir = Paths.get(outputDirectory);
            if (!Files.exists(reportDir)) {
                Files.createDirectories(reportDir);
            }
            
            // Generate report
            String reportFileName = generateReportFileName();
            Path reportPath = reportDir.resolve(reportFileName);
            
            // Generate report content
            String reportContent = generateReportContent(parameters);
            
            // Write report to file
            try (FileWriter writer = new FileWriter(reportPath.toFile())) {
                writer.write(reportContent);
            }
            
            String result = String.format(
                "Report generated successfully: %s (Size: %d bytes)",
                reportPath.toString(),
                Files.size(reportPath)
            );
            
            logger.info("Report generation job completed: {}", result);
            jobExecutionService.updateJobStatus(
                jobExecutionId,
                JobStatus.COMPLETED,
                result,
                null
            );
            
        } catch (Exception e) {
            logger.error("Report generation job failed: {}", e.getMessage(), e);
            jobExecutionService.updateJobStatus(
                jobExecutionId,
                JobStatus.FAILED,
                null,
                "Report generation failed: " + e.getMessage()
            );
        }
    }
    
    /**
     * Execute report generation job synchronously (for scheduled tasks)
     */
    public void executeScheduledReportGeneration() {
        logger.info("Executing scheduled report generation job");
        JobExecution jobExecution = jobExecutionService.createJobExecution(
            JobType.REPORT_GENERATION,
            "SCHEDULER"
        );
        executeReportGenerationJob(jobExecution.getId(), null);
    }
    
    /**
     * Generate report file name
     */
    private String generateReportFileName() {
        DateTimeFormatter formatter = DateTimeFormatter.ofPattern("yyyy-MM-dd_HH-mm-ss");
        return "report_" + LocalDateTime.now().format(formatter) + ".txt";
    }
    
    /**
     * Generate report content
     */
    private String generateReportContent(String parameters) {
        StringBuilder content = new StringBuilder();
        content.append("=== Job Execution Report ===\n");
        content.append("Generated at: ").append(LocalDateTime.now()).append("\n\n");
        
        // Get recent job executions
        List<com.example.jobscheduler.dto.JobExecutionDTO> recentJobs = 
            jobExecutionService.getAllJobExecutions();
        
        content.append("Total Job Executions: ").append(recentJobs.size()).append("\n\n");
        
        // Count by status
        long completed = recentJobs.stream()
            .filter(j -> j.getStatus() == com.example.jobscheduler.model.JobStatus.COMPLETED)
            .count();
        long failed = recentJobs.stream()
            .filter(j -> j.getStatus() == com.example.jobscheduler.model.JobStatus.FAILED)
            .count();
        long running = recentJobs.stream()
            .filter(j -> j.getStatus() == com.example.jobscheduler.model.JobStatus.RUNNING)
            .count();
        
        content.append("Status Summary:\n");
        content.append("  Completed: ").append(completed).append("\n");
        content.append("  Failed: ").append(failed).append("\n");
        content.append("  Running: ").append(running).append("\n\n");
        
        // Recent job executions
        content.append("Recent Job Executions:\n");
        recentJobs.stream()
            .limit(10)
            .forEach(job -> {
                content.append(String.format(
                    "  [%s] %s - %s (Started: %s)\n",
                    job.getStatus(),
                    job.getJobType(),
                    job.getTriggeredBy(),
                    job.getStartTime()
                ));
            });
        
        if (parameters != null && !parameters.isEmpty()) {
            content.append("\nParameters: ").append(parameters).append("\n");
        }
        
        return content.toString();
    }
}
