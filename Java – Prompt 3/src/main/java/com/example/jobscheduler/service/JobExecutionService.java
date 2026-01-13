package com.example.jobscheduler.service;

import com.example.jobscheduler.dto.JobExecutionDTO;
import com.example.jobscheduler.entity.JobExecution;
import com.example.jobscheduler.model.JobStatus;
import com.example.jobscheduler.model.JobType;
import com.example.jobscheduler.repository.JobExecutionRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.List;
import java.util.Optional;
import java.util.stream.Collectors;

@Service
public class JobExecutionService {
    
    @Autowired
    private JobExecutionRepository jobExecutionRepository;
    
    /**
     * Create a new job execution record
     */
    @Transactional
    public JobExecution createJobExecution(JobType jobType, String triggeredBy) {
        JobExecution jobExecution = new JobExecution();
        jobExecution.setJobType(jobType);
        jobExecution.setStatus(JobStatus.PENDING);
        jobExecution.setStartTime(LocalDateTime.now());
        jobExecution.setTriggeredBy(triggeredBy);
        return jobExecutionRepository.save(jobExecution);
    }
    
    /**
     * Update job status
     */
    @Transactional
    public JobExecution updateJobStatus(Long jobId, JobStatus status, String result, String errorMessage) {
        JobExecution jobExecution = jobExecutionRepository.findById(jobId)
            .orElseThrow(() -> new RuntimeException("Job execution not found: " + jobId));
        
        jobExecution.setStatus(status);
        jobExecution.setResult(result);
        jobExecution.setErrorMessage(errorMessage);
        
        if (status == JobStatus.COMPLETED || status == JobStatus.FAILED || status == JobStatus.CANCELLED) {
            jobExecution.setEndTime(LocalDateTime.now());
        }
        
        return jobExecutionRepository.save(jobExecution);
    }
    
    /**
     * Get job execution by ID
     */
    public Optional<JobExecutionDTO> getJobExecution(Long id) {
        return jobExecutionRepository.findById(id)
            .map(this::convertToDTO);
    }
    
    /**
     * Get all job executions
     */
    public List<JobExecutionDTO> getAllJobExecutions() {
        return jobExecutionRepository.findAll().stream()
            .map(this::convertToDTO)
            .collect(Collectors.toList());
    }
    
    /**
     * Get job executions by type
     */
    public List<JobExecutionDTO> getJobExecutionsByType(JobType jobType) {
        return jobExecutionRepository.findByJobTypeOrderByStartTimeDesc(jobType).stream()
            .map(this::convertToDTO)
            .collect(Collectors.toList());
    }
    
    /**
     * Get running jobs
     */
    public List<JobExecutionDTO> getRunningJobs() {
        return jobExecutionRepository.findByStatus(JobStatus.RUNNING).stream()
            .map(this::convertToDTO)
            .collect(Collectors.toList());
    }
    
    /**
     * Get latest job execution by type
     */
    public Optional<JobExecutionDTO> getLatestJobExecution(JobType jobType) {
        return jobExecutionRepository.findTopByJobTypeOrderByStartTimeDesc(jobType)
            .map(this::convertToDTO);
    }
    
    /**
     * Convert entity to DTO
     */
    private JobExecutionDTO convertToDTO(JobExecution jobExecution) {
        JobExecutionDTO dto = new JobExecutionDTO();
        dto.setId(jobExecution.getId());
        dto.setJobType(jobExecution.getJobType());
        dto.setStatus(jobExecution.getStatus());
        dto.setStartTime(jobExecution.getStartTime());
        dto.setEndTime(jobExecution.getEndTime());
        dto.setErrorMessage(jobExecution.getErrorMessage());
        dto.setResult(jobExecution.getResult());
        dto.setDetails(jobExecution.getDetails());
        dto.setTriggeredBy(jobExecution.getTriggeredBy());
        return dto;
    }
}
