package com.example.gateway.config;

import org.springframework.boot.context.properties.ConfigurationProperties;
import org.springframework.context.annotation.Configuration;

import java.util.HashMap;
import java.util.Map;

@Configuration
@ConfigurationProperties(prefix = "gateway.rate-limit")
public class RateLimitConfig {
    
    private Map<String, String> endpoints = new HashMap<>();
    
    public Map<String, String> getEndpoints() {
        return endpoints;
    }
    
    public void setEndpoints(Map<String, String> endpoints) {
        this.endpoints = endpoints;
    }
    
    /**
     * Parse endpoint limit configuration
     * Format: "limit:windowSeconds"
     * @param endpoint - Endpoint path
     * @return EndpointLimit or null if not configured
     */
    public GatewayProperties.RateLimit.EndpointLimit getEndpointLimit(String endpoint) {
        String config = endpoints.get(endpoint);
        if (config == null || config.isEmpty()) {
            return null;
        }
        
        String[] parts = config.split(":");
        if (parts.length != 2) {
            return null;
        }
        
        try {
            int limit = Integer.parseInt(parts[0].trim());
            int windowSeconds = Integer.parseInt(parts[1].trim());
            return new GatewayProperties.RateLimit.EndpointLimit(limit, windowSeconds);
        } catch (NumberFormatException e) {
            return null;
        }
    }
}
