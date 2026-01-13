package com.example.gateway.controller;

import com.example.gateway.service.ProxyService;
import jakarta.servlet.http.HttpServletRequest;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpMethod;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.util.StreamUtils;
import org.springframework.web.bind.annotation.*;

import java.io.IOException;
import java.nio.charset.StandardCharsets;

@RestController
@RequestMapping("/api/**")
public class GatewayController {
    
    @Autowired
    private ProxyService proxyService;
    
    @RequestMapping(method = {RequestMethod.GET, RequestMethod.POST, RequestMethod.PUT, 
                              RequestMethod.DELETE, RequestMethod.PATCH, RequestMethod.OPTIONS})
    public ResponseEntity<String> proxyRequest(
            HttpServletRequest request,
            @RequestBody(required = false) String body) {
        
        try {
            // Extract URI (remove /api prefix)
            String uri = request.getRequestURI().replaceFirst("^/api", "");
            if (uri.isEmpty()) {
                uri = "/";
            }
            
            // Add query string if present
            if (request.getQueryString() != null) {
                uri += "?" + request.getQueryString();
            }
            
            // Copy headers
            HttpHeaders headers = proxyService.copyHeaders(request);
            
            // Determine HTTP method
            HttpMethod method = HttpMethod.valueOf(request.getMethod());
            
            // Get request body if not provided
            if (body == null && hasRequestBody(method)) {
                try {
                    body = StreamUtils.copyToString(
                        request.getInputStream(), 
                        StandardCharsets.UTF_8
                    );
                } catch (IOException e) {
                    // Body might not be available
                }
            }
            
            // Forward request to backend
            ResponseEntity<String> response = proxyService.forwardRequest(
                method,
                uri,
                headers,
                body
            );
            
            return response;
            
        } catch (Exception e) {
            return ResponseEntity.status(HttpStatus.BAD_GATEWAY)
                .body("{\"error\":\"Bad Gateway\",\"message\":\"" + 
                      e.getMessage().replace("\"", "\\\"") + "\"}");
        }
    }
    
    /**
     * Check if HTTP method typically has a request body
     * @param method - HTTP method
     * @return true if method typically has body
     */
    private boolean hasRequestBody(HttpMethod method) {
        return method == HttpMethod.POST ||
               method == HttpMethod.PUT ||
               method == HttpMethod.PATCH;
    }
}
