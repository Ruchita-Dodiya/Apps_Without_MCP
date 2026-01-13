const fs = require('fs');
const path = require('path');

// Create logs directory if it doesn't exist
const logsDir = path.join(__dirname, '../../logs');
if (!fs.existsSync(logsDir)) {
  fs.mkdirSync(logsDir, { recursive: true });
}

const getTimestamp = () => {
  return new Date().toISOString();
};

const formatMessage = (level, message, ...args) => {
  const timestamp = getTimestamp();
  const formattedArgs = args.length > 0 ? ' ' + args.map(arg => 
    typeof arg === 'object' ? JSON.stringify(arg) : String(arg)
  ).join(' ') : '';
  return `[${timestamp}] [${level}] ${message}${formattedArgs}`;
};

const logger = {
  info: (message, ...args) => {
    const logMessage = formatMessage('INFO', message, ...args);
    console.log(logMessage);
    fs.appendFileSync(
      path.join(logsDir, 'app.log'),
      logMessage + '\n'
    );
  },
  
  error: (message, ...args) => {
    const logMessage = formatMessage('ERROR', message, ...args);
    console.error(logMessage);
    fs.appendFileSync(
      path.join(logsDir, 'app.log'),
      logMessage + '\n'
    );
  },
  
  warn: (message, ...args) => {
    const logMessage = formatMessage('WARN', message, ...args);
    console.warn(logMessage);
    fs.appendFileSync(
      path.join(logsDir, 'app.log'),
      logMessage + '\n'
    );
  },
  
  debug: (message, ...args) => {
    if (process.env.NODE_ENV === 'development') {
      const logMessage = formatMessage('DEBUG', message, ...args);
      console.debug(logMessage);
      fs.appendFileSync(
        path.join(logsDir, 'app.log'),
        logMessage + '\n'
      );
    }
  }
};

module.exports = logger;
