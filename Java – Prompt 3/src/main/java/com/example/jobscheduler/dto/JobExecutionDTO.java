package com.example.jobscheduler.dto;

import com.example.jobscheduler.model.JobStatus;
import com.example.jobscheduler.model.JobType;
import lombok.Data;

import java.time.LocalDateTime;

@Data
public class JobExecutionDTO {
    private Long id;
    private JobType jobType;
    private JobStatus status;
    private LocalDateTime startTime;
    private LocalDateTime endTime;
    private String errorMessage;
    private String result;
    private String details;
    private String triggeredBy;
}
