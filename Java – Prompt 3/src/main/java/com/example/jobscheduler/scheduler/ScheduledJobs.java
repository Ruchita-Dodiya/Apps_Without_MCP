package com.example.jobscheduler.scheduler;

import com.example.jobscheduler.service.CleanupJobService;
import com.example.jobscheduler.service.ReportGenerationJobService;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.scheduling.annotation.Scheduled;
import org.springframework.stereotype.Component;

@Component
public class ScheduledJobs {
    
    private static final Logger logger = LoggerFactory.getLogger(ScheduledJobs.class);
    
    @Autowired
    private CleanupJobService cleanupJobService;
    
    @Autowired
    private ReportGenerationJobService reportGenerationJobService;
    
    @Value("${job.cleanup.enabled:true}")
    private boolean cleanupEnabled;
    
    @Value("${job.report.enabled:true}")
    private boolean reportEnabled;
    
    /**
     * Scheduled cleanup job - runs daily at 2 AM
     */
    @Scheduled(cron = "${job.cleanup.schedule:0 0 2 * * ?}")
    public void scheduledCleanup() {
        if (!cleanupEnabled) {
            logger.debug("Cleanup job is disabled, skipping scheduled execution");
            return;
        }
        
        logger.info("Executing scheduled cleanup job");
        try {
            cleanupJobService.executeScheduledCleanup();
        } catch (Exception e) {
            logger.error("Error executing scheduled cleanup job", e);
        }
    }
    
    /**
     * Scheduled report generation - runs daily at midnight
     */
    @Scheduled(cron = "${job.report.schedule:0 0 0 * * ?}")
    public void scheduledReportGeneration() {
        if (!reportEnabled) {
            logger.debug("Report generation job is disabled, skipping scheduled execution");
            return;
        }
        
        logger.info("Executing scheduled report generation job");
        try {
            reportGenerationJobService.executeScheduledReportGeneration();
        } catch (Exception e) {
            logger.error("Error executing scheduled report generation job", e);
        }
    }
}
