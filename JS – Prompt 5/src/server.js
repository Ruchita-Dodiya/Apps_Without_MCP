const express = require('express');
const cors = require('cors');
const helmet = require('helmet');
const morgan = require('morgan');
const config = require('./config/config');
const logger = require('./utils/logger');
const { errorHandler, notFound } = require('./middleware/errorHandler');
const { generalLimiter } = require('./middleware/rateLimiter');

// Import routes
const apiRoutes = require('./routes/apiRoutes');

// Initialize Express app
const app = express();

// Security middleware
app.use(helmet());

// CORS configuration
app.use(cors({
  origin: config.corsOrigins,
  credentials: true,
}));

// General rate limiting (applied to all routes)
app.use('/api/', generalLimiter);

// Body parser middleware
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
    environment: config.nodeEnv,
    externalApi: {
      baseUrl: config.externalApiBaseUrl,
      timeout: config.externalApiTimeout,
      retries: config.externalApiRetries,
    },
  });
});

// API routes
app.use('/api', apiRoutes);

// Root endpoint
app.get('/', (req, res) => {
  res.json({
    success: true,
    message: 'Welcome to External API Backend',
    version: '1.0.0',
    endpoints: {
      posts: {
        list: 'GET /api/posts',
        get: 'GET /api/posts/:id',
        create: 'POST /api/posts',
        update: 'PUT /api/posts/:id',
        delete: 'DELETE /api/posts/:id',
      },
      users: {
        list: 'GET /api/users',
        get: 'GET /api/users/:id',
      },
      comments: {
        list: 'GET /api/posts/:postId/comments',
      },
      health: {
        circuitBreaker: 'GET /api/health/circuit-breaker',
      },
    },
    features: {
      retryLogic: 'Automatic retry with exponential backoff',
      circuitBreaker: 'Circuit breaker pattern to prevent cascading failures',
      errorHandling: 'Comprehensive error handling and transformation',
      rateLimiting: 'Rate limiting to prevent abuse',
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
  logger.info(`External API: ${config.externalApiBaseUrl}`);
  logger.info(`Retry configuration: ${config.externalApiRetries} retries, ${config.externalApiRetryDelay}ms base delay`);
  logger.info(`Circuit breaker: ${config.circuitBreakerThreshold} failures threshold`);
});

module.exports = app;
