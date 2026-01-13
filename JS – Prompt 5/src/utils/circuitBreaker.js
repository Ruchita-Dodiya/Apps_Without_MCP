const logger = require('./logger');
const config = require('../config/config');

/**
 * Circuit Breaker states
 */
const CircuitState = {
  CLOSED: 'CLOSED',     // Normal operation
  OPEN: 'OPEN',         // Failing, reject requests immediately
  HALF_OPEN: 'HALF_OPEN', // Testing if service recovered
};

/**
 * Circuit Breaker class
 * Implements circuit breaker pattern to prevent cascading failures
 */
class CircuitBreaker {
  constructor(options = {}) {
    this.name = options.name || 'circuit-breaker';
    this.threshold = options.threshold || config.circuitBreakerThreshold;
    this.timeout = options.timeout || config.circuitBreakerTimeout;
    this.resetTimeout = options.resetTimeout || config.circuitBreakerResetTimeout;
    
    this.state = CircuitState.CLOSED;
    this.failureCount = 0;
    this.lastFailureTime = null;
    this.successCount = 0;
    this.nextAttemptTime = null;
  }

  /**
   * Execute a function through the circuit breaker
   * @param {Function} fn - Async function to execute
   * @returns {Promise<any>} Result of the function
   */
  async execute(fn) {
    // Check if circuit should transition from OPEN to HALF_OPEN
    if (this.state === CircuitState.OPEN) {
      if (Date.now() >= this.nextAttemptTime) {
        logger.info(`Circuit breaker ${this.name} transitioning to HALF_OPEN`);
        this.state = CircuitState.HALF_OPEN;
        this.successCount = 0;
      } else {
        const remainingTime = Math.ceil((this.nextAttemptTime - Date.now()) / 1000);
        throw new Error(`Circuit breaker ${this.name} is OPEN. Try again in ${remainingTime} seconds.`);
      }
    }

    try {
      const result = await fn();
      
      // On success, reset failure count
      this.onSuccess();
      return result;
    } catch (error) {
      // On failure, increment failure count
      this.onFailure();
      throw error;
    }
  }

  /**
   * Handle successful execution
   */
  onSuccess() {
    this.failureCount = 0;
    
    if (this.state === CircuitState.HALF_OPEN) {
      // If we're in half-open and got a success, close the circuit
      logger.info(`Circuit breaker ${this.name} transitioning to CLOSED after successful test`);
      this.state = CircuitState.CLOSED;
      this.successCount = 0;
    }
  }

  /**
   * Handle failed execution
   */
  onFailure() {
    this.failureCount++;
    this.lastFailureTime = Date.now();
    
    if (this.state === CircuitState.HALF_OPEN) {
      // If we're testing and it failed, open the circuit again
      logger.warn(`Circuit breaker ${this.name} transitioning back to OPEN after failed test`);
      this.state = CircuitState.OPEN;
      this.nextAttemptTime = Date.now() + this.resetTimeout;
    } else if (this.failureCount >= this.threshold) {
      // If we've exceeded the threshold, open the circuit
      logger.error(
        `Circuit breaker ${this.name} opening after ${this.failureCount} failures (threshold: ${this.threshold})`
      );
      this.state = CircuitState.OPEN;
      this.nextAttemptTime = Date.now() + this.resetTimeout;
    }
  }

  /**
   * Get current circuit breaker status
   */
  getStatus() {
    return {
      name: this.name,
      state: this.state,
      failureCount: this.failureCount,
      lastFailureTime: this.lastFailureTime,
      nextAttemptTime: this.nextAttemptTime,
      isOpen: this.state === CircuitState.OPEN,
    };
  }

  /**
   * Reset circuit breaker to closed state
   */
  reset() {
    this.state = CircuitState.CLOSED;
    this.failureCount = 0;
    this.successCount = 0;
    this.lastFailureTime = null;
    this.nextAttemptTime = null;
    logger.info(`Circuit breaker ${this.name} manually reset`);
  }
}

/**
 * Circuit breaker manager
 * Manages multiple circuit breakers
 */
class CircuitBreakerManager {
  constructor() {
    this.breakers = new Map();
  }

  /**
   * Get or create a circuit breaker
   * @param {string} name - Circuit breaker name
   * @param {Object} options - Circuit breaker options
   * @returns {CircuitBreaker} Circuit breaker instance
   */
  getBreaker(name, options = {}) {
    if (!this.breakers.has(name)) {
      this.breakers.set(name, new CircuitBreaker({ name, ...options }));
    }
    return this.breakers.get(name);
  }

  /**
   * Get status of all circuit breakers
   * @returns {Array} Array of circuit breaker statuses
   */
  getAllStatuses() {
    return Array.from(this.breakers.values()).map(breaker => breaker.getStatus());
  }

  /**
   * Reset a specific circuit breaker
   * @param {string} name - Circuit breaker name
   */
  resetBreaker(name) {
    const breaker = this.breakers.get(name);
    if (breaker) {
      breaker.reset();
    }
  }

  /**
   * Reset all circuit breakers
   */
  resetAll() {
    this.breakers.forEach(breaker => breaker.reset());
  }
}

// Singleton instance
const circuitBreakerManager = new CircuitBreakerManager();

module.exports = {
  CircuitBreaker,
  CircuitBreakerManager,
  circuitBreakerManager,
  CircuitState,
};
