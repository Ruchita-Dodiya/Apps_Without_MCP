package com.example.fileprocessor.service;

import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.stereotype.Service;

import java.util.*;

@Service
public class JsonParserService {
    
    @Value("${json.validation.max-array-size:10000}")
    private int maxArraySize;
    
    private final ObjectMapper objectMapper = new ObjectMapper();
    
    /**
     * Parse JSON content and validate structure
     */
    public ParseResult parseJson(String jsonContent, List<String> requiredFields) {
        ParseResult result = new ParseResult();
        List<Map<String, Object>> records = new ArrayList<>();
        List<String> errors = new ArrayList<>();
        
        try {
            JsonNode rootNode = objectMapper.readTree(jsonContent);
            
            // Handle array of objects
            if (rootNode.isArray()) {
                if (rootNode.size() > maxArraySize) {
                    errors.add(String.format(
                        "JSON array exceeds maximum size of %d",
                        maxArraySize
                    ));
                }
                
                for (int i = 0; i < rootNode.size(); i++) {
                    JsonNode item = rootNode.get(i);
                    List<String> itemErrors = validateAndParseObject(item, requiredFields, i);
                    
                    if (itemErrors.isEmpty()) {
                        records.add(convertToMap(item));
                    } else {
                        result.addRowError(i + 1, itemErrors);
                    }
                }
            }
            // Handle single object
            else if (rootNode.isObject()) {
                List<String> itemErrors = validateAndParseObject(rootNode, requiredFields, 0);
                
                if (itemErrors.isEmpty()) {
                    records.add(convertToMap(rootNode));
                } else {
                    result.addRowError(1, itemErrors);
                }
            } else {
                errors.add("JSON must be an object or array of objects");
            }
            
            result.setRecords(records);
            result.setTotalRows(records.size());
            
        } catch (Exception e) {
            errors.add("Error parsing JSON: " + e.getMessage());
        }
        
        result.setErrors(errors);
        return result;
    }
    
    /**
     * Validate and parse JSON object
     */
    private List<String> validateAndParseObject(JsonNode node, List<String> requiredFields, int index) {
        List<String> errors = new ArrayList<>();
        
        if (!node.isObject()) {
            errors.add("Item at index " + index + " is not an object");
            return errors;
        }
        
        // Validate required fields
        if (requiredFields != null && !requiredFields.isEmpty()) {
            for (String field : requiredFields) {
                if (!node.has(field)) {
                    errors.add("Required field missing: " + field);
                }
            }
        }
        
        return errors;
    }
    
    /**
     * Convert JsonNode to Map
     */
    private Map<String, Object> convertToMap(JsonNode node) {
        Map<String, Object> map = new LinkedHashMap<>();
        node.fields().forEachRemaining(entry -> {
            JsonNode value = entry.getValue();
            if (value.isTextual()) {
                map.put(entry.getKey(), value.asText());
            } else if (value.isNumber()) {
                map.put(entry.getKey(), value.asNumber());
            } else if (value.isBoolean()) {
                map.put(entry.getKey(), value.asBoolean());
            } else if (value.isNull()) {
                map.put(entry.getKey(), null);
            } else {
                map.put(entry.getKey(), value.toString());
            }
        });
        return map;
    }
    
    /**
     * Parse result container
     */
    public static class ParseResult {
        private List<Map<String, Object>> records = new ArrayList<>();
        private List<String> errors = new ArrayList<>();
        private Map<Integer, List<String>> rowErrors = new HashMap<>();
        private int totalRows = 0;
        
        public List<Map<String, Object>> getRecords() {
            return records;
        }
        
        public void setRecords(List<Map<String, Object>> records) {
            this.records = records;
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
