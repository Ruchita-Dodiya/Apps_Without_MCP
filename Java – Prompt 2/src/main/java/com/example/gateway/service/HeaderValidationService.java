package com.example.gateway.service;

import com.example.gateway.config.GatewayProperties;
import jakarta.servlet.http.HttpServletRequest;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.util.Arrays;
import java.util.HashSet;
import java.util.Set;

@Service
public class HeaderValidationService {
    
    @Autowired
    private GatewayProperties gatewayProperties;
    
    /**
     * Validate request headers
     * @param request - HTTP request
     * @return Validation result with error message if invalid
     */
    public ValidationResult validateHeaders(HttpServletRequest request) {
        if (!gatewayProperties.getHeaderValidation().isEnabled()) {
            return ValidationResult.valid();
        }
        
        String requiredHeadersStr = gatewayProperties.getHeaderValidation().getRequiredHeaders();
        if (requiredHeadersStr == null || requiredHeadersStr.trim().isEmpty()) {
            return ValidationResult.valid();
        }
        
        Set<String> requiredHeaders = new HashSet<>(
            Arrays.asList(requiredHeadersStr.split(","))
        );
        
        for (String headerName : requiredHeaders) {
            headerName = headerName.trim();
            String headerValue = request.getHeader(headerName);
            
            if (headerValue == null || headerValue.trim().isEmpty()) {
                return ValidationResult.invalid(
                    "Required header missing: " + headerName
                );
            }
        }
        
        return ValidationResult.valid();
    }
    
    /**
     * Validation result
     */
    public static class ValidationResult {
        private final boolean valid;
        private final String errorMessage;
        
        private ValidationResult(boolean valid, String errorMessage) {
            this.valid = valid;
            this.errorMessage = errorMessage;
        }
        
        public static ValidationResult valid() {
            return new ValidationResult(true, null);
        }
        
        public static ValidationResult invalid(String errorMessage) {
            return new ValidationResult(false, errorMessage);
        }
        
        public boolean isValid() {
            return valid;
        }
        
        public String getErrorMessage() {
            return errorMessage;
        }
    }
}
