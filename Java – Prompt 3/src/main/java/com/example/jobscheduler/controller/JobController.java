package com.example.jobscheduler.controller;

import com.example.jobscheduler.dto.JobExecutionDTO;
import com.example.jobscheduler.dto.JobTriggerRequest;
import com.example.jobscheduler.model.JobStatus;
import com.example.jobscheduler.model.JobType;
import com.example.jobscheduler.service.CleanupJobService;
import com.example.jobscheduler.service.JobExecutionService;
import com.example.jobscheduler.service.ReportGenerationJobService;
import jakarta.validation.Valid;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.util.List;
import java.util.Optional;

@RestController
@RequestMapping("/api/jobs")
public class JobController {
    
    @Autowired
    private JobExecutionService jobExecutionService;
    
    @Autowired
    private CleanupJobService cleanupJobService;
    
    @Autowired
    private ReportGenerationJobService reportGenerationJobService;
    
    /**
     * Trigger a job manually
     */
    @PostMapping("/trigger")
    public ResponseEntity<?> triggerJob(@Valid @RequestBody JobTriggerRequest request) {
        try {
            JobExecutionDTO jobExecution = jobExecutionService.createJobExecution(
                request.getJobType(),
                "API"
            );
            
            // Execute job asynchronously based on type
            switch (request.getJobType()) {
                case CLEANUP:
                    cleanupJobService.executeCleanupJob(jobExecution.getId());
                    break;
                case REPORT_GENERATION:
                    reportGenerationJobService.executeReportGenerationJob(
                        jobExecution.getId(),
                        request.getParameters()
                    );
                    break;
                default:
                    return ResponseEntity.badRequest()
                        .body("Unsupported job type: " + request.getJobType());
            }
            
            return ResponseEntity.status(HttpStatus.ACCEPTED)
                .body(jobExecution);
                
        } catch (Exception e) {
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR)
                .body("Error triggering job: " + e.getMessage());
        }
    }
    
    /**
     * Get job execution by ID
     */
    @GetMapping("/{id}")
    public ResponseEntity<?> getJobExecution(@PathVariable Long id) {
        Optional<JobExecutionDTO> jobExecution = jobExecutionService.getJobExecution(id);
        
        if (jobExecution.isPresent()) {
            return ResponseEntity.ok(jobExecution.get());
        } else {
            return ResponseEntity.notFound().build();
        }
    }
    
    /**
     * Get all job executions
     */
    @GetMapping
    public ResponseEntity<List<JobExecutionDTO>> getAllJobExecutions() {
        return ResponseEntity.ok(jobExecutionService.getAllJobExecutions());
    }
    
    /**
     * Get job executions by type
     */
    @GetMapping("/type/{jobType}")
    public ResponseEntity<List<JobExecutionDTO>> getJobExecutionsByType(
            @PathVariable JobType jobType) {
        return ResponseEntity.ok(jobExecutionService.getJobExecutionsByType(jobType));
    }
    
    /**
     * Get running jobs
     */
    @GetMapping("/running")
    public ResponseEntity<List<JobExecutionDTO>> getRunningJobs() {
        return ResponseEntity.ok(jobExecutionService.getRunningJobs());
    }
    
    /**
     * Get latest job execution by type
     */
    @GetMapping("/latest/{jobType}")
    public ResponseEntity<?> getLatestJobExecution(@PathVariable JobType jobType) {
        Optional<JobExecutionDTO> jobExecution = 
            jobExecutionService.getLatestJobExecution(jobType);
        
        if (jobExecution.isPresent()) {
            return ResponseEntity.ok(jobExecution.get());
        } else {
            return ResponseEntity.notFound().build();
        }
    }
}
