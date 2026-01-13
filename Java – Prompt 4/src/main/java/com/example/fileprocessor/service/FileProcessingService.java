package com.example.fileprocessor.service;

import com.example.fileprocessor.entity.FileProcessingRecord;
import com.example.fileprocessor.entity.ProcessedRecord;
import com.example.fileprocessor.model.FileType;
import com.example.fileprocessor.model.ProcessingStatus;
import com.example.fileprocessor.repository.FileProcessingRecordRepository;
import com.example.fileprocessor.repository.ProcessedRecordRepository;
import com.fasterxml.jackson.databind.ObjectMapper;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.scheduling.annotation.Async;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.multipart.MultipartFile;

import java.time.LocalDateTime;
import java.util.List;
import java.util.Map;
import java.util.Optional;

@Service
public class FileProcessingService {
    
    private static final Logger logger = LoggerFactory.getLogger(FileProcessingService.class);
    
    @Autowired
    private FileProcessingRecordRepository fileProcessingRecordRepository;
    
    @Autowired
    private ProcessedRecordRepository processedRecordRepository;
    
    @Autowired
    private FileStorageService fileStorageService;
    
    @Autowired
    private CsvParserService csvParserService;
    
    @Autowired
    private JsonParserService jsonParserService;
    
    private final ObjectMapper objectMapper = new ObjectMapper();
    
    /**
     * Process uploaded file asynchronously
     */
    @Async
    @Transactional
    public void processFile(Long processingId) {
        Optional<FileProcessingRecord> recordOpt = fileProcessingRecordRepository.findById(processingId);
        if (recordOpt.isEmpty()) {
            logger.error("File processing record not found: {}", processingId);
            return;
        }
        
        FileProcessingRecord record = recordOpt.get();
        record.setStatus(ProcessingStatus.PROCESSING);
        record.setProcessingStartTime(LocalDateTime.now());
        fileProcessingRecordRepository.save(record);
        
        try {
            // Read file content
            String fileContent = fileStorageService.readFileContent(record.getFilePath());
            
            long processedCount = 0;
            long failedCount = 0;
            StringBuilder resultSummary = new StringBuilder();
            
            if (record.getFileType() == FileType.CSV) {
                // Parse CSV
                CsvParserService.ParseResult csvResult = csvParserService.parseCsv(fileContent, null);
                
                record.setTotalRecords((long) csvResult.getTotalRows());
                
                // Process each record
                for (int i = 0; i < csvResult.getRecords().size(); i++) {
                    Map<String, String> recordData = csvResult.getRecords().get(i);
                    int rowNumber = i + 2; // +2 because row 1 is header, and we're 0-indexed
                    
                    List<String> rowErrors = csvResult.getRowErrors().get(rowNumber);
                    boolean isValid = rowErrors == null || rowErrors.isEmpty();
                    
                    saveProcessedRecord(record.getId(), rowNumber, recordData, rowErrors, isValid);
                    
                    if (isValid) {
                        processedCount++;
                    } else {
                        failedCount++;
                    }
                }
                
                // Build result summary
                resultSummary.append("CSV Processing Summary:\n");
                resultSummary.append("Total Rows: ").append(csvResult.getTotalRows()).append("\n");
                resultSummary.append("Processed: ").append(processedCount).append("\n");
                resultSummary.append("Failed: ").append(failedCount).append("\n");
                
                if (!csvResult.getErrors().isEmpty()) {
                    resultSummary.append("Errors: ").append(String.join(", ", csvResult.getErrors()));
                }
                
            } else if (record.getFileType() == FileType.JSON) {
                // Parse JSON
                JsonParserService.ParseResult jsonResult = jsonParserService.parseJson(fileContent, null);
                
                record.setTotalRecords((long) jsonResult.getTotalRows());
                
                // Process each record
                for (int i = 0; i < jsonResult.getRecords().size(); i++) {
                    Map<String, Object> recordData = jsonResult.getRecords().get(i);
                    int itemNumber = i + 1;
                    
                    List<String> itemErrors = jsonResult.getRowErrors().get(itemNumber);
                    boolean isValid = itemErrors == null || itemErrors.isEmpty();
                    
                    saveProcessedRecord(record.getId(), itemNumber, recordData, itemErrors, isValid);
                    
                    if (isValid) {
                        processedCount++;
                    } else {
                        failedCount++;
                    }
                }
                
                // Build result summary
                resultSummary.append("JSON Processing Summary:\n");
                resultSummary.append("Total Items: ").append(jsonResult.getTotalRows()).append("\n");
                resultSummary.append("Processed: ").append(processedCount).append("\n");
                resultSummary.append("Failed: ").append(failedCount).append("\n");
                
                if (!jsonResult.getErrors().isEmpty()) {
                    resultSummary.append("Errors: ").append(String.join(", ", jsonResult.getErrors()));
                }
            }
            
            record.setProcessedRecords(processedCount);
            record.setFailedRecords(failedCount);
            record.setProcessingResult(resultSummary.toString());
            record.setStatus(ProcessingStatus.COMPLETED);
            record.setProcessingEndTime(LocalDateTime.now());
            
            logger.info("File processing completed: {} - Processed: {}, Failed: {}", 
                record.getFileName(), processedCount, failedCount);
            
        } catch (Exception e) {
            logger.error("Error processing file: {}", e.getMessage(), e);
            record.setStatus(ProcessingStatus.FAILED);
            record.setErrorMessage("Processing failed: " + e.getMessage());
            record.setProcessingEndTime(LocalDateTime.now());
        }
        
        fileProcessingRecordRepository.save(record);
    }
    
    /**
     * Save processed record
     */
    private void saveProcessedRecord(Long fileProcessingRecordId, int rowNumber, 
                                     Object recordData, List<String> errors, boolean isValid) {
        try {
            ProcessedRecord processedRecord = new ProcessedRecord();
            processedRecord.setFileProcessingRecordId(fileProcessingRecordId);
            processedRecord.setRowNumber(rowNumber);
            processedRecord.setRecordData(objectMapper.writeValueAsString(recordData));
            processedRecord.setValidationErrors(errors != null ? String.join("; ", errors) : null);
            processedRecord.setIsValid(isValid);
            
            processedRecordRepository.save(processedRecord);
        } catch (Exception e) {
            logger.error("Error saving processed record: {}", e.getMessage());
        }
    }
    
    /**
     * Create file processing record
     */
    @Transactional
    public FileProcessingRecord createProcessingRecord(MultipartFile file, FileType fileType) {
        try {
            // Store file
            String filePath = fileStorageService.storeFile(file);
            
            // Create record
            FileProcessingRecord record = new FileProcessingRecord();
            record.setFileName(filePath.substring(filePath.lastIndexOf("/") + 1));
            record.setOriginalFileName(file.getOriginalFilename());
            record.setFileType(fileType);
            record.setStatus(ProcessingStatus.PENDING);
            record.setFilePath(filePath);
            
            return fileProcessingRecordRepository.save(record);
        } catch (Exception e) {
            logger.error("Error creating processing record: {}", e.getMessage());
            throw new RuntimeException("Failed to create processing record: " + e.getMessage());
        }
    }
    
    /**
     * Get processing record by ID
     */
    public Optional<FileProcessingRecord> getProcessingRecord(Long id) {
        return fileProcessingRecordRepository.findById(id);
    }
    
    /**
     * Get all processing records
     */
    public List<FileProcessingRecord> getAllProcessingRecords() {
        return fileProcessingRecordRepository.findAll();
    }
    
    /**
     * Get processing records by status
     */
    public List<FileProcessingRecord> getProcessingRecordsByStatus(ProcessingStatus status) {
        return fileProcessingRecordRepository.findByStatus(status);
    }
}
