package com.example.gateway.service;

import com.example.gateway.config.GatewayProperties;
import jakarta.servlet.http.HttpServletRequest;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.util.StreamUtils;

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.util.Enumeration;
import java.util.HashMap;
import java.util.Map;

@Service
public class RequestLoggingService {
    
    @Autowired
    private GatewayProperties gatewayProperties;
    
    /**
     * Log incoming request
     * @param request - HTTP request
     * @param requestBody - Request body (if available)
     */
    public void logRequest(HttpServletRequest request, String requestBody) {
        if (!gatewayProperties.getLogging().isEnabled()) {
            return;
        }
        
        Map<String, Object> logData = new HashMap<>();
        logData.put("timestamp", LocalDateTime.now());
        logData.put("method", request.getMethod());
        logData.put("uri", request.getRequestURI());
        logData.put("queryString", request.getQueryString());
        logData.put("remoteAddr", getClientIpAddress(request));
        logData.put("userAgent", request.getHeader("User-Agent"));
        
        if (gatewayProperties.getLogging().isLogHeaders()) {
            logData.put("headers", getHeaders(request));
        }
        
        if (gatewayProperties.getLogging().isLogBody() && requestBody != null) {
            String body = requestBody.length() > gatewayProperties.getLogging().getMaxBodyLength()
                ? requestBody.substring(0, gatewayProperties.getLogging().getMaxBodyLength()) + "..."
                : requestBody;
            logData.put("body", body);
        }
        
        System.out.println("REQUEST: " + logData);
    }
    
    /**
     * Log outgoing response
     * @param request - HTTP request
     * @param statusCode - Response status code
     * @param responseTime - Response time in milliseconds
     */
    public void logResponse(HttpServletRequest request, int statusCode, long responseTime) {
        if (!gatewayProperties.getLogging().isEnabled()) {
            return;
        }
        
        Map<String, Object> logData = new HashMap<>();
        logData.put("timestamp", LocalDateTime.now());
        logData.put("method", request.getMethod());
        logData.put("uri", request.getRequestURI());
        logData.put("statusCode", statusCode);
        logData.put("responseTime", responseTime + "ms");
        logData.put("remoteAddr", getClientIpAddress(request));
        
        System.out.println("RESPONSE: " + logData);
    }
    
    /**
     * Extract request body from request
     * @param request - HTTP request
     * @return Request body as string
     */
    public String extractRequestBody(HttpServletRequest request) {
        try {
            byte[] bodyBytes = StreamUtils.copyToByteArray(request.getInputStream());
            return new String(bodyBytes, StandardCharsets.UTF_8);
        } catch (IOException e) {
            return null;
        }
    }
    
    /**
     * Get all request headers
     * @param request - HTTP request
     * @return Map of headers
     */
    private Map<String, String> getHeaders(HttpServletRequest request) {
        Map<String, String> headers = new HashMap<>();
        Enumeration<String> headerNames = request.getHeaderNames();
        
        while (headerNames.hasMoreElements()) {
            String headerName = headerNames.nextElement();
            headers.put(headerName, request.getHeader(headerName));
        }
        
        return headers;
    }
    
    /**
     * Get client IP address
     * @param request - HTTP request
     * @return Client IP address
     */
    private String getClientIpAddress(HttpServletRequest request) {
        String xForwardedFor = request.getHeader("X-Forwarded-For");
        if (xForwardedFor != null && !xForwardedFor.isEmpty()) {
            return xForwardedFor.split(",")[0].trim();
        }
        
        String xRealIp = request.getHeader("X-Real-IP");
        if (xRealIp != null && !xRealIp.isEmpty()) {
            return xRealIp;
        }
        
        return request.getRemoteAddr();
    }
}
