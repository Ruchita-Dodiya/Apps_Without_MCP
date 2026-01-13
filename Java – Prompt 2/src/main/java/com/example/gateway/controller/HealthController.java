package com.example.gateway.controller;

import com.example.gateway.service.RateLimitService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;

import java.time.LocalDateTime;
import java.util.HashMap;
import java.util.Map;

@RestController
public class HealthController {
    
    @Autowired
    private RateLimitService rateLimitService;
    
    @GetMapping("/health")
    public ResponseEntity<Map<String, Object>> health() {
        Map<String, Object> response = new HashMap<>();
        response.put("status", "UP");
        response.put("timestamp", LocalDateTime.now());
        response.put("service", "API Gateway");
        return ResponseEntity.ok(response);
    }
    
    @GetMapping("/actuator/gateway/stats")
    public ResponseEntity<Map<String, Object>> getGatewayStats() {
        Map<String, Object> stats = new HashMap<>();
        stats.put("timestamp", LocalDateTime.now());
        stats.put("rateLimitingEnabled", true);
        // Add more stats as needed
        return ResponseEntity.ok(stats);
    }
}
