package com.example.fileprocessor.controller;

import com.example.fileprocessor.dto.FileProcessingStatusDTO;
import com.example.fileprocessor.dto.FileUploadResponse;
import com.example.fileprocessor.entity.FileProcessingRecord;
import com.example.fileprocessor.model.FileType;
import com.example.fileprocessor.model.ProcessingStatus;
import com.example.fileprocessor.service.FileProcessingService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;
import org.springframework.web.multipart.MultipartFile;

import java.util.List;
import java.util.Optional;
import java.util.stream.Collectors;

@RestController
@RequestMapping("/api/files")
public class FileProcessingController {
    
    @Autowired
    private FileProcessingService fileProcessingService;
    
    @Value("${file.processing.async:true}")
    private boolean asyncProcessing;
    
    /**
     * Upload and process CSV or JSON file
     */
    @PostMapping("/upload")
    public ResponseEntity<?> uploadFile(@RequestParam("file") MultipartFile file) {
        try {
            // Validate file
            if (file.isEmpty()) {
                return ResponseEntity.badRequest()
                    .body("File is empty");
            }
            
            String originalFilename = file.getOriginalFilename();
            if (originalFilename == null) {
                return ResponseEntity.badRequest()
                    .body("File name is required");
            }
            
            // Determine file type
            FileType fileType = determineFileType(originalFilename);
            if (fileType == null) {
                return ResponseEntity.badRequest()
                    .body("Unsupported file type. Only CSV and JSON files are supported");
            }
            
            // Create processing record
            FileProcessingRecord record = fileProcessingService.createProcessingRecord(file, fileType);
            
            // Start processing
            if (asyncProcessing) {
                fileProcessingService.processFile(record.getId());
            } else {
                // Synchronous processing (not recommended for large files)
                fileProcessingService.processFile(record.getId());
            }
            
            return ResponseEntity.status(HttpStatus.ACCEPTED)
                .body(new FileUploadResponse(
                    record.getId(),
                    "File uploaded and processing started",
                    originalFilename
                ));
                
        } catch (Exception e) {
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR)
                .body("Error uploading file: " + e.getMessage());
        }
    }
    
    /**
     * Get processing status by ID
     */
    @GetMapping("/status/{id}")
    public ResponseEntity<?> getProcessingStatus(@PathVariable Long id) {
        Optional<FileProcessingRecord> recordOpt = fileProcessingService.getProcessingRecord(id);
        
        if (recordOpt.isEmpty()) {
            return ResponseEntity.notFound().build();
        }
        
        FileProcessingStatusDTO dto = convertToDTO(recordOpt.get());
        return ResponseEntity.ok(dto);
    }
    
    /**
     * Get all processing records
     */
    @GetMapping("/status")
    public ResponseEntity<List<FileProcessingStatusDTO>> getAllProcessingStatus() {
        List<FileProcessingStatusDTO> dtos = fileProcessingService.getAllProcessingRecords().stream()
            .map(this::convertToDTO)
            .collect(Collectors.toList());
        
        return ResponseEntity.ok(dtos);
    }
    
    /**
     * Get processing records by status
     */
    @GetMapping("/status/status/{status}")
    public ResponseEntity<List<FileProcessingStatusDTO>> getProcessingStatusByStatus(
            @PathVariable ProcessingStatus status) {
        List<FileProcessingStatusDTO> dtos = fileProcessingService
            .getProcessingRecordsByStatus(status).stream()
            .map(this::convertToDTO)
            .collect(Collectors.toList());
        
        return ResponseEntity.ok(dtos);
    }
    
    /**
     * Determine file type from filename
     */
    private FileType determineFileType(String filename) {
        String lowerFilename = filename.toLowerCase();
        if (lowerFilename.endsWith(".csv")) {
            return FileType.CSV;
        } else if (lowerFilename.endsWith(".json")) {
            return FileType.JSON;
        }
        return null;
    }
    
    /**
     * Convert entity to DTO
     */
    private FileProcessingStatusDTO convertToDTO(FileProcessingRecord record) {
        FileProcessingStatusDTO dto = new FileProcessingStatusDTO();
        dto.setId(record.getId());
        dto.setFileName(record.getFileName());
        dto.setOriginalFileName(record.getOriginalFileName());
        dto.setFileType(record.getFileType());
        dto.setStatus(record.getStatus());
        dto.setUploadTime(record.getUploadTime());
        dto.setProcessingStartTime(record.getProcessingStartTime());
        dto.setProcessingEndTime(record.getProcessingEndTime());
        dto.setErrorMessage(record.getErrorMessage());
        dto.setProcessingResult(record.getProcessingResult());
        dto.setTotalRecords(record.getTotalRecords());
        dto.setProcessedRecords(record.getProcessedRecords());
        dto.setFailedRecords(record.getFailedRecords());
        return dto;
    }
}
