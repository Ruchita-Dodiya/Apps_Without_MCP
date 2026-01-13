package com.example.jobscheduler.dto;

import com.example.jobscheduler.model.JobType;
import jakarta.validation.constraints.NotNull;
import lombok.Data;

@Data
public class JobTriggerRequest {
    @NotNull(message = "Job type is required")
    private JobType jobType;
    
    private String parameters; // JSON string for job-specific parameters
}
