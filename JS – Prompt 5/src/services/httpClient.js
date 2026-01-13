const axios = require('axios');
const config = require('../config/config');
const logger = require('../utils/logger');
const { retry } = require('../utils/retry');
const { circuitBreakerManager } = require('../utils/circuitBreaker');

/**
 * Create axios instance with default configuration
 */
const createAxiosInstance = (baseURL) => {
  return axios.create({
    baseURL,
    timeout: config.externalApiTimeout,
    headers: {
      'Content-Type': 'application/json',
      'Accept': 'application/json',
    },
  });
};

/**
 * HTTP Client service with retry logic and circuit breaker
 */
class HttpClient {
  constructor(baseURL, options = {}) {
    this.baseURL = baseURL;
    this.axiosInstance = createAxiosInstance(baseURL);
    this.circuitBreaker = circuitBreakerManager.getBreaker(`http-${baseURL}`, {
      threshold: options.circuitBreakerThreshold || config.circuitBreakerThreshold,
      timeout: options.circuitBreakerTimeout || config.circuitBreakerTimeout,
      resetTimeout: options.circuitBreakerResetTimeout || config.circuitBreakerResetTimeout,
    });
    
    // Setup request interceptor for logging
    this.axiosInstance.interceptors.request.use(
      (config) => {
        logger.debug(`HTTP Request: ${config.method.toUpperCase()} ${config.url}`);
        return config;
      },
      (error) => {
        logger.error('HTTP Request Error:', error.message);
        return Promise.reject(error);
      }
    );
    
    // Setup response interceptor for logging
    this.axiosInstance.interceptors.response.use(
      (response) => {
        logger.debug(`HTTP Response: ${response.status} ${response.config.url}`);
        return response;
      },
      (error) => {
        logger.error(`HTTP Error: ${error.response?.status || 'NETWORK'} ${error.config?.url || 'unknown'}`);
        return Promise.reject(error);
      }
    );
  }

  /**
   * Make HTTP GET request with retry and circuit breaker
   * @param {string} url - Request URL
   * @param {Object} config - Axios request config
   * @returns {Promise<any>} Response data
   */
  async get(url, config = {}) {
    return this.request('GET', url, null, config);
  }

  /**
   * Make HTTP POST request with retry and circuit breaker
   * @param {string} url - Request URL
   * @param {any} data - Request data
   * @param {Object} config - Axios request config
   * @returns {Promise<any>} Response data
   */
  async post(url, data = null, config = {}) {
    return this.request('POST', url, data, config);
  }

  /**
   * Make HTTP PUT request with retry and circuit breaker
   * @param {string} url - Request URL
   * @param {any} data - Request data
   * @param {Object} config - Axios request config
   * @returns {Promise<any>} Response data
   */
  async put(url, data = null, config = {}) {
    return this.request('PUT', url, data, config);
  }

  /**
   * Make HTTP DELETE request with retry and circuit breaker
   * @param {string} url - Request URL
   * @param {Object} config - Axios request config
   * @returns {Promise<any>} Response data
   */
  async delete(url, config = {}) {
    return this.request('DELETE', url, null, config);
  }

  /**
   * Make HTTP request with retry and circuit breaker
   * @param {string} method - HTTP method
   * @param {string} url - Request URL
   * @param {any} data - Request data
   * @param {Object} requestConfig - Axios request config
   * @returns {Promise<any>} Response data
   */
  async request(method, url, data = null, requestConfig = {}) {
    const operation = `${method} ${url}`;
    
    // Execute through circuit breaker
    const result = await this.circuitBreaker.execute(async () => {
      // Execute with retry logic
      return await retry(
        async () => {
          const response = await this.axiosInstance.request({
            method,
            url,
            data,
            ...requestConfig,
          });
          return response.data;
        },
        {
          maxRetries: requestConfig.maxRetries || config.externalApiRetries,
          delay: requestConfig.retryDelay || config.externalApiRetryDelay,
          operation,
          shouldRetry: (error) => {
            // Don't retry 4xx errors (client errors)
            if (error.response && error.response.status >= 400 && error.response.status < 500) {
              return false;
            }
            // Retry network errors, timeouts, and 5xx errors
            return true;
          },
        }
      );
    });
    
    return result;
  }

  /**
   * Get circuit breaker status
   */
  getCircuitBreakerStatus() {
    return this.circuitBreaker.getStatus();
  }
}

module.exports = HttpClient;
