package com.example.gateway.service;

import com.example.gateway.config.GatewayProperties;
import com.example.gateway.config.RateLimitConfig;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.time.Instant;
import java.util.Map;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.atomic.AtomicInteger;

@Service
public class RateLimitService {
    
    @Autowired
    private GatewayProperties gatewayProperties;
    
    @Autowired
    private RateLimitConfig rateLimitConfig;
    
    // In-memory rate limit storage (key: clientId:endpoint, value: RequestWindow)
    private final Map<String, RequestWindow> rateLimitStore = new ConcurrentHashMap<>();
    
    /**
     * Check if request is within rate limit
     * @param clientId - Client identifier (IP address or user ID)
     * @param endpoint - Request endpoint
     * @return true if within limit, false if exceeded
     */
    public boolean isAllowed(String clientId, String endpoint) {
        if (!gatewayProperties.getRateLimit().isEnabled()) {
            return true;
        }
        
        // Get endpoint-specific limit or use default
        GatewayProperties.RateLimit.EndpointLimit endpointLimit = 
            rateLimitConfig.getEndpointLimit(endpoint);
        
        // Fallback to gateway properties if not in config
        if (endpointLimit == null) {
            endpointLimit = gatewayProperties.getRateLimit().getEndpoints().get(endpoint);
        }
        
        int limit = endpointLimit != null 
            ? endpointLimit.getLimit() 
            : gatewayProperties.getRateLimit().getDefaultLimit();
        
        int windowSeconds = endpointLimit != null 
            ? endpointLimit.getWindowSeconds() 
            : gatewayProperties.getRateLimit().getDefaultWindowSeconds();
        
        String key = clientId + ":" + endpoint;
        RequestWindow window = rateLimitStore.computeIfAbsent(
            key, 
            k -> new RequestWindow(limit, windowSeconds)
        );
        
        return window.isAllowed();
    }
    
    /**
     * Get remaining requests for a client and endpoint
     * @param clientId - Client identifier
     * @param endpoint - Request endpoint
     * @return Remaining requests
     */
    public int getRemainingRequests(String clientId, String endpoint) {
        String key = clientId + ":" + endpoint;
        RequestWindow window = rateLimitStore.get(key);
        
        if (window == null) {
            GatewayProperties.RateLimit.EndpointLimit endpointLimit = 
                rateLimitConfig.getEndpointLimit(endpoint);
            if (endpointLimit == null) {
                endpointLimit = gatewayProperties.getRateLimit().getEndpoints().get(endpoint);
            }
            int limit = endpointLimit != null 
                ? endpointLimit.getLimit() 
                : gatewayProperties.getRateLimit().getDefaultLimit();
            return limit;
        }
        
        return window.getRemaining();
    }
    
    /**
     * Get reset time for rate limit window
     * @param clientId - Client identifier
     * @param endpoint - Request endpoint
     * @return Reset timestamp in seconds
     */
    public long getResetTime(String clientId, String endpoint) {
        String key = clientId + ":" + endpoint;
        RequestWindow window = rateLimitStore.get(key);
        
        if (window == null) {
            return Instant.now().getEpochSecond();
        }
        
        return window.getResetTime();
    }
    
    /**
     * Request window for tracking rate limits
     */
    private static class RequestWindow {
        private final int limit;
        private final int windowSeconds;
        private final AtomicInteger count;
        private long windowStart;
        
        public RequestWindow(int limit, int windowSeconds) {
            this.limit = limit;
            this.windowSeconds = windowSeconds;
            this.count = new AtomicInteger(0);
            this.windowStart = Instant.now().getEpochSecond();
        }
        
        public boolean isAllowed() {
            long now = Instant.now().getEpochSecond();
            
            // Reset window if expired
            if (now - windowStart >= windowSeconds) {
                count.set(0);
                windowStart = now;
            }
            
            // Check if limit exceeded
            if (count.get() >= limit) {
                return false;
            }
            
            // Increment and allow
            count.incrementAndGet();
            return true;
        }
        
        public int getRemaining() {
            long now = Instant.now().getEpochSecond();
            
            if (now - windowStart >= windowSeconds) {
                return limit;
            }
            
            return Math.max(0, limit - count.get());
        }
        
        public long getResetTime() {
            return windowStart + windowSeconds;
        }
    }
}
