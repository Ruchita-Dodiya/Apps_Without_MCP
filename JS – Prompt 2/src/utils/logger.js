const fs = require('fs');
const path = require('path');
const config = require('../config/config');

// Create logs directory if it doesn't exist
const logsDir = path.dirname(config.logFile);
if (!fs.existsSync(logsDir)) {
  fs.mkdirSync(logsDir, { recursive: true });
}

/**
 * Get formatted timestamp
 */
const getTimestamp = () => {
  return new Date().toISOString();
};

/**
 * Format log message
 */
const formatMessage = (level, message, ...args) => {
  const timestamp = getTimestamp();
  const formattedArgs = args.length > 0 
    ? ' ' + args.map(arg => 
        typeof arg === 'object' ? JSON.stringify(arg, null, 2) : String(arg)
      ).join(' ')
    : '';
  return `[${timestamp}] [${level}] ${message}${formattedArgs}`;
};

/**
 * Write to log file
 */
const writeToFile = (message) => {
  try {
    fs.appendFileSync(config.logFile, message + '\n');
  } catch (error) {
    console.error('Error writing to log file:', error.message);
  }
};

/**
 * Logger utility with different log levels
 */
const logger = {
  info: (message, ...args) => {
    const logMessage = formatMessage('INFO', message, ...args);
    console.log(logMessage);
    writeToFile(logMessage);
  },
  
  error: (message, ...args) => {
    const logMessage = formatMessage('ERROR', message, ...args);
    console.error(logMessage);
    writeToFile(logMessage);
  },
  
  warn: (message, ...args) => {
    const logMessage = formatMessage('WARN', message, ...args);
    console.warn(logMessage);
    writeToFile(logMessage);
  },
  
  debug: (message, ...args) => {
    if (config.nodeEnv === 'development' || config.logLevel === 'debug') {
      const logMessage = formatMessage('DEBUG', message, ...args);
      console.debug(logMessage);
      writeToFile(logMessage);
    }
  }
};

module.exports = logger;
