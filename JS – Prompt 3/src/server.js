const express = require('express');
const cors = require('cors');
const helmet = require('helmet');
const morgan = require('morgan');
const rateLimit = require('express-rate-limit');
const connectDB = require('./config/database');
const config = require('./config/config');
const logger = require('./utils/logger');
const { errorHandler, notFound } = require('./middleware/errorHandler');

// Import routes
const fileRoutes = require('./routes/fileRoutes');

// Connect to database
connectDB();

// Initialize Express app
const app = express();

// Security middleware
app.use(helmet());

// CORS configuration
app.use(cors({
  origin: config.corsOrigins,
  credentials: true,
}));

// Rate limiting
const limiter = rateLimit({
  windowMs: config.rateLimitWindowMs,
  max: config.rateLimitMax,
  message: {
    success: false,
    message: 'Too many requests from this IP, please try again later.',
  },
  standardHeaders: true,
  legacyHeaders: false,
});

app.use('/api/', limiter);

// Body parser middleware (for JSON, not for multipart/form-data)
app.use(express.json());
app.use(express.urlencoded({ extended: true }));

// Logging middleware
if (config.nodeEnv === 'development') {
  app.use(morgan('dev'));
} else {
  app.use(morgan('combined'));
}

// Health check endpoint
app.get('/health', (req, res) => {
  res.json({
    success: true,
    message: 'Server is running',
    timestamp: new Date().toISOString(),
    uploadDir: config.uploadDir,
    maxFileSize: `${config.maxFileSize / (1024 * 1024)}MB`,
    allowedTypes: config.allowedMimeTypes.length,
  });
});

// API routes
app.use('/api/files', fileRoutes);

// Root endpoint
app.get('/', (req, res) => {
  res.json({
    success: true,
    message: 'Welcome to File Upload Service',
    version: '1.0.0',
    endpoints: {
      upload: 'POST /api/files/upload',
      list: 'GET /api/files',
      get: 'GET /api/files/:id',
      download: 'GET /api/files/:id/download',
      stats: 'GET /api/files/:id/stats',
      delete: 'DELETE /api/files/:id',
    },
    configuration: {
      maxFileSize: `${config.maxFileSize / (1024 * 1024)}MB`,
      maxFiles: config.maxFiles,
      allowedExtensions: config.allowedExtensions,
      allowedMimeTypes: config.allowedMimeTypes,
    },
  });
});

// 404 handler
app.use(notFound);

// Error handler (must be last)
app.use(errorHandler);

// Start server
const PORT = config.port;
app.listen(PORT, () => {
  logger.info(`Server running in ${config.nodeEnv} mode on port ${PORT}`);
  logger.info(`Upload directory: ${config.uploadDir}`);
  logger.info(`Max file size: ${config.maxFileSize / (1024 * 1024)}MB`);
  logger.info(`Allowed file types: ${config.allowedMimeTypes.length}`);
});

module.exports = app;
