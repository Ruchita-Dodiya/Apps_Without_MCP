package com.example.fileprocessor.entity;

import jakarta.persistence.*;
import lombok.Data;

import java.time.LocalDateTime;

@Entity
@Table(name = "processed_records")
@Data
public class ProcessedRecord {
    
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private Long id;
    
    @Column(nullable = false)
    private Long fileProcessingRecordId;
    
    @Column(nullable = false)
    private Integer rowNumber;
    
    @Column(columnDefinition = "TEXT")
    private String recordData;
    
    @Column(columnDefinition = "TEXT")
    private String validationErrors;
    
    private Boolean isValid;
    
    @Column(nullable = false)
    private LocalDateTime processedAt;
    
    @PrePersist
    protected void onCreate() {
        if (processedAt == null) {
            processedAt = LocalDateTime.now();
        }
    }
}
