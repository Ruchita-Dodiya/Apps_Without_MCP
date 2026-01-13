package com.example.fileprocessor.entity;

import com.example.fileprocessor.model.FileType;
import com.example.fileprocessor.model.ProcessingStatus;
import jakarta.persistence.*;
import lombok.Data;

import java.time.LocalDateTime;

@Entity
@Table(name = "file_processing_records")
@Data
public class FileProcessingRecord {
    
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private Long id;
    
    @Column(nullable = false)
    private String fileName;
    
    @Column(nullable = false)
    private String originalFileName;
    
    @Column(nullable = false)
    @Enumerated(EnumType.STRING)
    private FileType fileType;
    
    @Column(nullable = false)
    @Enumerated(EnumType.STRING)
    private ProcessingStatus status;
    
    @Column(nullable = false)
    private LocalDateTime uploadTime;
    
    private LocalDateTime processingStartTime;
    
    private LocalDateTime processingEndTime;
    
    @Column(length = 2000)
    private String errorMessage;
    
    @Column(length = 5000)
    private String processingResult;
    
    private Long totalRecords;
    
    private Long processedRecords;
    
    private Long failedRecords;
    
    @Column(length = 1000)
    private String filePath;
    
    @PrePersist
    protected void onCreate() {
        if (uploadTime == null) {
            uploadTime = LocalDateTime.now();
        }
        if (status == null) {
            status = ProcessingStatus.PENDING;
        }
    }
}
