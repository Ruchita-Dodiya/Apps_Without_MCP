const jwt = require('jsonwebtoken');
const config = require('../config/config');
const logger = require('./logger');

/**
 * Generate JWT access token
 * @param {Object} payload - Token payload (should include userId)
 * @returns {string} JWT token
 */
const generateAccessToken = (payload) => {
  try {
    return jwt.sign(
      { ...payload, type: 'access' },
      config.jwtSecret,
      { expiresIn: config.jwtExpiresIn }
    );
  } catch (error) {
    logger.error('Error generating access token:', error.message);
    throw error;
  }
};

/**
 * Generate JWT refresh token
 * @param {Object} payload - Token payload (should include userId)
 * @returns {string} JWT refresh token
 */
const generateRefreshToken = (payload) => {
  try {
    return jwt.sign(
      { ...payload, type: 'refresh' },
      config.jwtSecret,
      { expiresIn: config.jwtRefreshExpiresIn }
    );
  } catch (error) {
    logger.error('Error generating refresh token:', error.message);
    throw error;
  }
};

/**
 * Verify JWT token
 * @param {string} token - JWT token
 * @param {string} expectedType - Expected token type ('access' or 'refresh')
 * @returns {Object} Decoded token payload
 */
const verifyToken = (token, expectedType = 'access') => {
  try {
    const decoded = jwt.verify(token, config.jwtSecret);
    
    // Verify token type
    if (decoded.type !== expectedType) {
      throw new Error(`Invalid token type. Expected ${expectedType}, got ${decoded.type}`);
    }
    
    return decoded;
  } catch (error) {
    if (error.name === 'TokenExpiredError') {
      logger.warn('Token expired');
      throw new Error('Token expired');
    } else if (error.name === 'JsonWebTokenError') {
      logger.warn('Invalid token');
      throw new Error('Invalid token');
    }
    logger.error('Token verification error:', error.message);
    throw error;
  }
};

/**
 * Decode JWT token without verification (for debugging)
 * @param {string} token - JWT token
 * @returns {Object} Decoded token payload
 */
const decodeToken = (token) => {
  try {
    return jwt.decode(token);
  } catch (error) {
    logger.error('Error decoding token:', error.message);
    throw error;
  }
};

module.exports = {
  generateAccessToken,
  generateRefreshToken,
  verifyToken,
  decodeToken,
};
