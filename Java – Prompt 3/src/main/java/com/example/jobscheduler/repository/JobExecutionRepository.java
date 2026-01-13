package com.example.jobscheduler.repository;

import com.example.jobscheduler.entity.JobExecution;
import com.example.jobscheduler.model.JobStatus;
import com.example.jobscheduler.model.JobType;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.stereotype.Repository;

import java.time.LocalDateTime;
import java.util.List;
import java.util.Optional;

@Repository
public interface JobExecutionRepository extends JpaRepository<JobExecution, Long> {
    
    List<JobExecution> findByJobTypeOrderByStartTimeDesc(JobType jobType);
    
    List<JobExecution> findByStatus(JobStatus status);
    
    List<JobExecution> findByStartTimeBetween(LocalDateTime start, LocalDateTime end);
    
    @Query("SELECT j FROM JobExecution j WHERE j.jobType = :jobType AND j.status = :status")
    List<JobExecution> findRunningJobsByType(JobType jobType, JobStatus status);
    
    Optional<JobExecution> findTopByJobTypeOrderByStartTimeDesc(JobType jobType);
}
