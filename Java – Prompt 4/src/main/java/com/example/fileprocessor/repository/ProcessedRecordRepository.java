package com.example.fileprocessor.repository;

import com.example.fileprocessor.entity.ProcessedRecord;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.stereotype.Repository;

import java.util.List;

@Repository
public interface ProcessedRecordRepository extends JpaRepository<ProcessedRecord, Long> {
    
    List<ProcessedRecord> findByFileProcessingRecordId(Long fileProcessingRecordId);
    
    @Query("SELECT COUNT(p) FROM ProcessedRecord p WHERE p.fileProcessingRecordId = :fileProcessingRecordId AND p.isValid = true")
    Long countValidRecords(Long fileProcessingRecordId);
    
    @Query("SELECT COUNT(p) FROM ProcessedRecord p WHERE p.fileProcessingRecordId = :fileProcessingRecordId AND p.isValid = false")
    Long countInvalidRecords(Long fileProcessingRecordId);
}
