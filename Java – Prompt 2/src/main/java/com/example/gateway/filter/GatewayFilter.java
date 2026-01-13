package com.example.gateway.filter;

import com.example.gateway.service.HeaderValidationService;
import com.example.gateway.service.RateLimitService;
import com.example.gateway.service.RequestLoggingService;
import jakarta.servlet.FilterChain;
import jakarta.servlet.ServletException;
import jakarta.servlet.http.HttpServletRequest;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpMethod;
import org.springframework.http.HttpStatus;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Component;
import org.springframework.web.filter.OncePerRequestFilter;
import org.springframework.web.util.ContentCachingRequestWrapper;
import org.springframework.web.util.ContentCachingResponseWrapper;

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.time.Instant;

@Component
public class GatewayFilter extends OncePerRequestFilter {
    
    @Autowired
    private RateLimitService rateLimitService;
    
    @Autowired
    private RequestLoggingService requestLoggingService;
    
    @Autowired
    private HeaderValidationService headerValidationService;
    
    @Override
    protected void doFilterInternal(
            HttpServletRequest request,
            HttpServletResponse response,
            FilterChain filterChain) throws ServletException, IOException {
        
        long startTime = System.currentTimeMillis();
        String clientId = getClientId(request);
        String endpoint = request.getRequestURI();
        
        // Wrap request and response to enable body reading
        ContentCachingRequestWrapper wrappedRequest = new ContentCachingRequestWrapper(request);
        ContentCachingResponseWrapper wrappedResponse = new ContentCachingResponseWrapper(response);
        
        try {
            // 1. Header Validation
            HeaderValidationService.ValidationResult headerValidation = 
                headerValidationService.validateHeaders(wrappedRequest);
            
            if (!headerValidation.isValid()) {
                sendErrorResponse(wrappedResponse, HttpStatus.BAD_REQUEST, 
                    headerValidation.getErrorMessage());
                return;
            }
            
            // 2. Rate Limiting
            if (!rateLimitService.isAllowed(clientId, endpoint)) {
                int remaining = rateLimitService.getRemainingRequests(clientId, endpoint);
                long resetTime = rateLimitService.getResetTime(clientId, endpoint);
                
                wrappedResponse.setStatus(HttpStatus.TOO_MANY_REQUESTS.value());
                wrappedResponse.setHeader("X-RateLimit-Limit", 
                    String.valueOf(rateLimitService.getRemainingRequests(clientId, endpoint) + 1));
                wrappedResponse.setHeader("X-RateLimit-Remaining", String.valueOf(remaining));
                wrappedResponse.setHeader("X-RateLimit-Reset", String.valueOf(resetTime));
                wrappedResponse.setContentType(MediaType.APPLICATION_JSON_VALUE);
                
                String errorJson = String.format(
                    "{\"error\":\"Rate limit exceeded\",\"message\":\"Too many requests. Try again after %d seconds\"}",
                    resetTime - Instant.now().getEpochSecond()
                );
                wrappedResponse.getWriter().write(errorJson);
                wrappedResponse.copyBodyToResponse();
                return;
            }
            
            // Add rate limit headers to response
            int remaining = rateLimitService.getRemainingRequests(clientId, endpoint);
            long resetTime = rateLimitService.getResetTime(clientId, endpoint);
            wrappedResponse.setHeader("X-RateLimit-Limit", 
                String.valueOf(remaining + 1));
            wrappedResponse.setHeader("X-RateLimit-Remaining", String.valueOf(remaining - 1));
            wrappedResponse.setHeader("X-RateLimit-Reset", String.valueOf(resetTime));
            
            // 3. Request Logging
            String requestBody = new String(
                wrappedRequest.getContentAsByteArray(), 
                StandardCharsets.UTF_8
            );
            requestLoggingService.logRequest(wrappedRequest, requestBody);
            
            // 4. Continue filter chain
            filterChain.doFilter(wrappedRequest, wrappedResponse);
            
            // 5. Response Logging
            long responseTime = System.currentTimeMillis() - startTime;
            requestLoggingService.logResponse(
                wrappedRequest, 
                wrappedResponse.getStatus(), 
                responseTime
            );
            
        } catch (Exception e) {
            logger.error("Error in gateway filter", e);
            sendErrorResponse(wrappedResponse, HttpStatus.INTERNAL_SERVER_ERROR, 
                "Internal gateway error");
        } finally {
            wrappedResponse.copyBodyToResponse();
        }
    }
    
    /**
     * Get client identifier (IP address)
     * @param request - HTTP request
     * @return Client ID
     */
    private String getClientId(HttpServletRequest request) {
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
    
    /**
     * Send error response
     * @param response - HTTP response
     * @param status - HTTP status
     * @param message - Error message
     */
    private void sendErrorResponse(
            HttpServletResponse response,
            HttpStatus status,
            String message) throws IOException {
        
        response.setStatus(status.value());
        response.setContentType(MediaType.APPLICATION_JSON_VALUE);
        
        String errorJson = String.format(
            "{\"error\":\"%s\",\"message\":\"%s\"}",
            status.getReasonPhrase(),
            message
        );
        
        response.getWriter().write(errorJson);
    }
    
    @Override
    protected boolean shouldNotFilter(HttpServletRequest request) {
        // Skip filtering for actuator endpoints
        String path = request.getRequestURI();
        return path.startsWith("/actuator") || path.equals("/health");
    }
}
