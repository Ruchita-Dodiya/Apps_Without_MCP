package com.example.jobscheduler.entity;

import com.example.jobscheduler.model.JobStatus;
import com.example.jobscheduler.model.JobType;
import jakarta.persistence.*;
import lombok.Data;

import java.time.LocalDateTime;

@Entity
@Table(name = "job_executions")
@Data
public class JobExecution {
    
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private Long id;
    
    @Column(nullable = false)
    @Enumerated(EnumType.STRING)
    private JobType jobType;
    
    @Column(nullable = false)
    @Enumerated(EnumType.STRING)
    private JobStatus status;
    
    @Column(nullable = false)
    private LocalDateTime startTime;
    
    private LocalDateTime endTime;
    
    private String errorMessage;
    
    private String result;
    
    @Column(length = 1000)
    private String details;
    
    @Column(nullable = false)
    private String triggeredBy;
    
    @PrePersist
    protected void onCreate() {
        if (startTime == null) {
            startTime = LocalDateTime.now();
        }
    }
}
