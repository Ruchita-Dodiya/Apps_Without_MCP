require('dotenv').config();

/**
 * Application configuration
 * Loads from environment variables with sensible defaults
 */
const config = {
  // Server configuration
  port: process.env.PORT || 3000,
  nodeEnv: process.env.NODE_ENV || 'development',
  
  // External API configuration
  externalApiBaseUrl: process.env.EXTERNAL_API_BASE_URL || 'https://jsonplaceholder.typicode.com',
  externalApiTimeout: parseInt(process.env.EXTERNAL_API_TIMEOUT) || 10000, // 10 seconds
  externalApiRetries: parseInt(process.env.EXTERNAL_API_RETRIES) || 3,
  externalApiRetryDelay: parseInt(process.env.EXTERNAL_API_RETRY_DELAY) || 1000, // 1 second
  externalApiRetryBackoff: process.env.EXTERNAL_API_RETRY_BACKOFF !== 'false', // exponential backoff
  
  // Circuit breaker configuration
  circuitBreakerThreshold: parseInt(process.env.CIRCUIT_BREAKER_THRESHOLD) || 5, // failures before opening
  circuitBreakerTimeout: parseInt(process.env.CIRCUIT_BREAKER_TIMEOUT) || 60000, // 1 minute
  circuitBreakerResetTimeout: parseInt(process.env.CIRCUIT_BREAKER_RESET_TIMEOUT) || 30000, // 30 seconds
  
  // Rate limiting configuration
  rateLimitWindowMs: parseInt(process.env.RATE_LIMIT_WINDOW_MS) || 15 * 60 * 1000, // 15 minutes
  rateLimitMax: parseInt(process.env.RATE_LIMIT_MAX) || 100, // requests per window
  
  // CORS configuration
  corsOrigins: process.env.CORS_ORIGINS
    ? process.env.CORS_ORIGINS.split(',').map(origin => origin.trim())
    : ['*'],
  
  // Logging
  logLevel: process.env.LOG_LEVEL || 'info',
  logFile: process.env.LOG_FILE || 'logs/app.log',
};

// Validate required configuration
if (!config.externalApiBaseUrl) {
  console.warn('WARNING: EXTERNAL_API_BASE_URL not set. Using default.');
}

module.exports = config;
