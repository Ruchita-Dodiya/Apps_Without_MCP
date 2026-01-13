package com.example.fileprocessor.service;

import com.opencsv.CSVReader;
import com.opencsv.exceptions.CsvException;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.stereotype.Service;

import java.io.IOException;
import java.io.StringReader;
import java.util.*;

@Service
public class CsvParserService {
    
    @Value("${csv.validation.max-rows:10000}")
    private int maxRows;
    
    @Value("${csv.validation.allow-empty-rows:false}")
    private boolean allowEmptyRows;
    
    /**
     * Parse CSV content and validate structure
     */
    public ParseResult parseCsv(String csvContent, List<String> requiredHeaders) {
        ParseResult result = new ParseResult();
        List<Map<String, String>> records = new ArrayList<>();
        List<String> errors = new ArrayList<>();
        
        try (CSVReader reader = new CSVReader(new StringReader(csvContent))) {
            List<String[]> allRows = reader.readAll();
            
            if (allRows.isEmpty()) {
                errors.add("CSV file is empty");
                result.setErrors(errors);
                return result;
            }
            
            // Extract headers from first row
            String[] headers = allRows.get(0);
            if (headers == null || headers.length == 0) {
                errors.add("CSV file has no headers");
                result.setErrors(errors);
                return result;
            }
            
            // Validate required headers
            Set<String> headerSet = new HashSet<>(Arrays.asList(headers));
            if (requiredHeaders != null && !requiredHeaders.isEmpty()) {
                for (String requiredHeader : requiredHeaders) {
                    if (!headerSet.contains(requiredHeader.trim())) {
                        errors.add("Required header missing: " + requiredHeader);
                    }
                }
            }
            
            // Check row limit
            if (allRows.size() - 1 > maxRows) {
                errors.add(String.format("CSV file exceeds maximum row limit of %d", maxRows));
            }
            
            // Parse data rows
            for (int i = 1; i < allRows.size(); i++) {
                String[] row = allRows.get(i);
                List<String> rowErrors = new ArrayList<>();
                
                // Check if row is empty
                boolean isEmptyRow = Arrays.stream(row).allMatch(cell -> 
                    cell == null || cell.trim().isEmpty()
                );
                
                if (isEmptyRow && !allowEmptyRows) {
                    rowErrors.add("Empty row at line " + (i + 1));
                    continue;
                }
                
                // Map row to header-value pairs
                Map<String, String> record = new LinkedHashMap<>();
                for (int j = 0; j < headers.length && j < row.length; j++) {
                    record.put(headers[j].trim(), row[j] != null ? row[j].trim() : "");
                }
                
                // Check for missing columns
                if (row.length < headers.length) {
                    rowErrors.add(String.format(
                        "Row %d has %d columns, expected %d",
                        i + 1,
                        row.length,
                        headers.length
                    ));
                }
                
                if (!rowErrors.isEmpty()) {
                    result.addRowError(i + 1, rowErrors);
                }
                
                records.add(record);
            }
            
            result.setRecords(records);
            result.setHeaders(Arrays.asList(headers));
            result.setTotalRows(records.size());
            
        } catch (IOException | CsvException e) {
            errors.add("Error parsing CSV: " + e.getMessage());
        }
        
        result.setErrors(errors);
        return result;
    }
    
    /**
     * Parse result container
     */
    public static class ParseResult {
        private List<Map<String, String>> records = new ArrayList<>();
        private List<String> headers = new ArrayList<>();
        private List<String> errors = new ArrayList<>();
        private Map<Integer, List<String>> rowErrors = new HashMap<>();
        private int totalRows = 0;
        
        public List<Map<String, String>> getRecords() {
            return records;
        }
        
        public void setRecords(List<Map<String, String>> records) {
            this.records = records;
        }
        
        public List<String> getHeaders() {
            return headers;
        }
        
        public void setHeaders(List<String> headers) {
            this.headers = headers;
        }
        
        public List<String> getErrors() {
            return errors;
        }
        
        public void setErrors(List<String> errors) {
            this.errors = errors;
        }
        
        public Map<Integer, List<String>> getRowErrors() {
            return rowErrors;
        }
        
        public void addRowError(int rowNumber, List<String> errors) {
            rowErrors.put(rowNumber, errors);
        }
        
        public int getTotalRows() {
            return totalRows;
        }
        
        public void setTotalRows(int totalRows) {
            this.totalRows = totalRows;
        }
        
        public boolean isValid() {
            return errors.isEmpty() && rowErrors.isEmpty();
        }
    }
}
