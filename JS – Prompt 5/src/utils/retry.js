const logger = require('./logger');
const config = require('../config/config');

/**
 * Sleep utility for delays
 * @param {number} ms - Milliseconds to sleep
 * @returns {Promise<void>}
 */
const sleep = (ms) => {
  return new Promise(resolve => setTimeout(resolve, ms));
};

/**
 * Calculate exponential backoff delay
 * @param {number} attempt - Current attempt number (0-indexed)
 * @param {number} baseDelay - Base delay in milliseconds
 * @returns {number} Calculated delay in milliseconds
 */
const calculateBackoffDelay = (attempt, baseDelay) => {
  if (!config.externalApiRetryBackoff) {
    return baseDelay;
  }
  return baseDelay * Math.pow(2, attempt);
};

/**
 * Retry a function with exponential backoff
 * @param {Function} fn - Async function to retry
 * @param {Object} options - Retry options
 * @param {number} options.maxRetries - Maximum number of retries
 * @param {number} options.delay - Base delay between retries in ms
 * @param {Function} options.shouldRetry - Function to determine if error should be retried
 * @param {string} options.operation - Operation name for logging
 * @returns {Promise<any>} Result of the function
 */
const retry = async (fn, options = {}) => {
  const {
    maxRetries = config.externalApiRetries,
    delay = config.externalApiRetryDelay,
    shouldRetry = (error) => {
      // Retry on network errors, timeouts, and 5xx errors
      if (error.code === 'ECONNABORTED' || error.code === 'ETIMEDOUT') {
        return true;
      }
      if (error.response) {
        const status = error.response.status;
        return status >= 500 || status === 429; // Retry on server errors and rate limits
      }
      return true; // Retry on other errors by default
    },
    operation = 'operation',
  } = options;

  let lastError;
  
  for (let attempt = 0; attempt <= maxRetries; attempt++) {
    try {
      const result = await fn();
      
      if (attempt > 0) {
        logger.info(`Retry successful for ${operation} after ${attempt} attempt(s)`);
      }
      
      return result;
    } catch (error) {
      lastError = error;
      
      // Check if we should retry this error
      if (!shouldRetry(error)) {
        logger.warn(`Error not retryable for ${operation}:`, error.message);
        throw error;
      }
      
      // Don't retry on last attempt
      if (attempt >= maxRetries) {
        logger.error(`Max retries (${maxRetries}) exceeded for ${operation}:`, error.message);
        break;
      }
      
      // Calculate delay with exponential backoff
      const retryDelay = calculateBackoffDelay(attempt, delay);
      
      logger.warn(
        `Retry attempt ${attempt + 1}/${maxRetries} for ${operation} after ${retryDelay}ms. Error: ${error.message}`
      );
      
      await sleep(retryDelay);
    }
  }
  
  // All retries exhausted
  throw lastError;
};

module.exports = {
  retry,
  sleep,
  calculateBackoffDelay,
};
