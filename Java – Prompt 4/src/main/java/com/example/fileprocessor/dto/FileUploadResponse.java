package com.example.fileprocessor.dto;

import lombok.AllArgsConstructor;
import lombok.Data;

@Data
@AllArgsConstructor
public class FileUploadResponse {
    private Long processingId;
    private String message;
    private String fileName;
}
