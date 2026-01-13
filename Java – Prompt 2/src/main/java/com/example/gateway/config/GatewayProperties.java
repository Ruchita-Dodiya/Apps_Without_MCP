package com.example.gateway.config;

import org.springframework.boot.context.properties.ConfigurationProperties;
import org.springframework.stereotype.Component;

import java.util.HashMap;
import java.util.Map;

@Component
@ConfigurationProperties(prefix = "gateway")
public class GatewayProperties {
    
    private Backend backend = new Backend();
    private RateLimit rateLimit = new RateLimit();
    private Logging logging = new Logging();
    private HeaderValidation headerValidation = new HeaderValidation();
    
    public Backend getBackend() {
        return backend;
    }
    
    public void setBackend(Backend backend) {
        this.backend = backend;
    }
    
    public RateLimit getRateLimit() {
        return rateLimit;
    }
    
    public void setRateLimit(RateLimit rateLimit) {
        this.rateLimit = rateLimit;
    }
    
    public Logging getLogging() {
        return logging;
    }
    
    public void setLogging(Logging logging) {
        this.logging = logging;
    }
    
    public HeaderValidation getHeaderValidation() {
        return headerValidation;
    }
    
    public void setHeaderValidation(HeaderValidation headerValidation) {
        this.headerValidation = headerValidation;
    }
    
    public static class Backend {
        private String baseUrl = "http://localhost:3000";
        private int timeout = 10000;
        
        public String getBaseUrl() {
            return baseUrl;
        }
        
        public void setBaseUrl(String baseUrl) {
            this.baseUrl = baseUrl;
        }
        
        public int getTimeout() {
            return timeout;
        }
        
        public void setTimeout(int timeout) {
            this.timeout = timeout;
        }
    }
    
    public static class RateLimit {
        private boolean enabled = true;
        private int defaultLimit = 100;
        private int defaultWindowSeconds = 60;
        private boolean useRedis = false;
        private Map<String, EndpointLimit> endpoints = new HashMap<>();
        
        public boolean isEnabled() {
            return enabled;
        }
        
        public void setEnabled(boolean enabled) {
            this.enabled = enabled;
        }
        
        public int getDefaultLimit() {
            return defaultLimit;
        }
        
        public void setDefaultLimit(int defaultLimit) {
            this.defaultLimit = defaultLimit;
        }
        
        public int getDefaultWindowSeconds() {
            return defaultWindowSeconds;
        }
        
        public void setDefaultWindowSeconds(int defaultWindowSeconds) {
            this.defaultWindowSeconds = defaultWindowSeconds;
        }
        
        public boolean isUseRedis() {
            return useRedis;
        }
        
        public void setUseRedis(boolean useRedis) {
            this.useRedis = useRedis;
        }
        
        public Map<String, EndpointLimit> getEndpoints() {
            return endpoints;
        }
        
        public void setEndpoints(Map<String, EndpointLimit> endpoints) {
            this.endpoints = endpoints;
        }
        
        public static class EndpointLimit {
            private int limit;
            private int windowSeconds;
            
            public EndpointLimit() {
            }
            
            public EndpointLimit(int limit, int windowSeconds) {
                this.limit = limit;
                this.windowSeconds = windowSeconds;
            }
            
            public int getLimit() {
                return limit;
            }
            
            public void setLimit(int limit) {
                this.limit = limit;
            }
            
            public int getWindowSeconds() {
                return windowSeconds;
            }
            
            public void setWindowSeconds(int windowSeconds) {
                this.windowSeconds = windowSeconds;
            }
        }
    }
    
    public static class Logging {
        private boolean enabled = true;
        private boolean logHeaders = true;
        private boolean logBody = false;
        private int maxBodyLength = 1000;
        
        public boolean isEnabled() {
            return enabled;
        }
        
        public void setEnabled(boolean enabled) {
            this.enabled = enabled;
        }
        
        public boolean isLogHeaders() {
            return logHeaders;
        }
        
        public void setLogHeaders(boolean logHeaders) {
            this.logHeaders = logHeaders;
        }
        
        public boolean isLogBody() {
            return logBody;
        }
        
        public void setLogBody(boolean logBody) {
            this.logBody = logBody;
        }
        
        public int getMaxBodyLength() {
            return maxBodyLength;
        }
        
        public void setMaxBodyLength(int maxBodyLength) {
            this.maxBodyLength = maxBodyLength;
        }
    }
    
    public static class HeaderValidation {
        private boolean enabled = true;
        private String requiredHeaders = "";
        private String allowedHeaders = "*";
        
        public boolean isEnabled() {
            return enabled;
        }
        
        public void setEnabled(boolean enabled) {
            this.enabled = enabled;
        }
        
        public String getRequiredHeaders() {
            return requiredHeaders;
        }
        
        public void setRequiredHeaders(String requiredHeaders) {
            this.requiredHeaders = requiredHeaders;
        }
        
        public String getAllowedHeaders() {
            return allowedHeaders;
        }
        
        public void setAllowedHeaders(String allowedHeaders) {
            this.allowedHeaders = allowedHeaders;
        }
    }
}
