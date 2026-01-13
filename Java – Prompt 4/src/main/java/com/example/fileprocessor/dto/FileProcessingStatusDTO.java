package com.example.fileprocessor.dto;

import com.example.fileprocessor.model.FileType;
import com.example.fileprocessor.model.ProcessingStatus;
import lombok.Data;

import java.time.LocalDateTime;

@Data
public class FileProcessingStatusDTO {
    private Long id;
    private String fileName;
    private String originalFileName;
    private FileType fileType;
    private ProcessingStatus status;
    private LocalDateTime uploadTime;
    private LocalDateTime processingStartTime;
    private LocalDateTime processingEndTime;
    private String errorMessage;
    private String processingResult;
    private Long totalRecords;
    private Long processedRecords;
    private Long failedRecords;
}
