package com.example.fileprocessor.repository;

import com.example.fileprocessor.entity.FileProcessingRecord;
import com.example.fileprocessor.model.FileType;
import com.example.fileprocessor.model.ProcessingStatus;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.List;
import java.util.Optional;

@Repository
public interface FileProcessingRecordRepository extends JpaRepository<FileProcessingRecord, Long> {
    
    List<FileProcessingRecord> findByStatus(ProcessingStatus status);
    
    List<FileProcessingRecord> findByFileType(FileType fileType);
    
    List<FileProcessingRecord> findByStatusOrderByUploadTimeDesc(ProcessingStatus status);
    
    Optional<FileProcessingRecord> findByFileName(String fileName);
}
