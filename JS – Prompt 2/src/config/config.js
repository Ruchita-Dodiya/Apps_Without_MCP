require('dotenv').config();

/**
 * Application configuration
 * Loads from environment variables with sensible defaults
 */
const config = {
  // Server configuration
  port: process.env.PORT || 3000,
  nodeEnv: process.env.NODE_ENV || 'development',
  
  // Database configuration
  mongodbUri: process.env.MONGODB_URI || 'mongodb://localhost:27017/userpermissions',
  
  // JWT configuration
  jwtSecret: process.env.JWT_SECRET || 'your-secret-key-change-this-in-production',
  jwtExpiresIn: process.env.JWT_EXPIRES_IN || '24h',
  jwtRefreshExpiresIn: process.env.JWT_REFRESH_EXPIRES_IN || '7d',
  
  // Password hashing configuration
  bcryptSaltRounds: parseInt(process.env.BCRYPT_SALT_ROUNDS) || 10,
  
  // CORS configuration
  corsOrigins: process.env.CORS_ORIGINS 
    ? process.env.CORS_ORIGINS.split(',').map(origin => origin.trim())
    : ['*'],
  
  // Rate limiting configuration
  rateLimitWindowMs: parseInt(process.env.RATE_LIMIT_WINDOW_MS) || 15 * 60 * 1000, // 15 minutes
  rateLimitMax: parseInt(process.env.RATE_LIMIT_MAX) || 100, // requests per window
  
  // Password policy
  passwordMinLength: parseInt(process.env.PASSWORD_MIN_LENGTH) || 8,
  passwordRequireUppercase: process.env.PASSWORD_REQUIRE_UPPERCASE !== 'false',
  passwordRequireLowercase: process.env.PASSWORD_REQUIRE_LOWERCASE !== 'false',
  passwordRequireNumbers: process.env.PASSWORD_REQUIRE_NUMBERS !== 'false',
  passwordRequireSpecial: process.env.PASSWORD_REQUIRE_SPECIAL !== 'false',
  
  // Logging
  logLevel: process.env.LOG_LEVEL || 'info',
  logFile: process.env.LOG_FILE || 'logs/app.log',
};

// Validate required configuration
if (config.nodeEnv === 'production' && config.jwtSecret === 'your-secret-key-change-this-in-production') {
  console.warn('WARNING: Using default JWT secret in production! Set JWT_SECRET environment variable.');
}

module.exports = config;
