# External API Backend

A production-ready Node.js backend that interacts with external APIs, featuring robust retry logic, circuit breaker pattern, comprehensive error handling, and graceful failure management.

## Features

- **External API Integration**: Seamless interaction with external APIs
- **Retry Logic**: Automatic retry with exponential backoff
- **Circuit Breaker**: Prevents cascading failures
- **Error Handling**: Comprehensive error handling and transformation
- **Rate Limiting**: Protects against abuse
- **Structured Logging**: Detailed logging for debugging and monitoring
- **Graceful Degradation**: Handles failures gracefully

## Project Structure

```
.
├── src/
│   ├── config/                 # Configuration files
│   │   └── config.js          # Application configuration
│   ├── controllers/            # Request handlers
│   │   └── apiController.js   # API controllers
│   ├── middleware/             # Custom middleware
│   │   ├── errorHandler.js    # Error handling middleware
│   │   └── rateLimiter.js     # Rate limiting middleware
│   ├── routes/                 # Route definitions
│   │   └── apiRoutes.js        # API routes
│   ├── services/               # Business logic layer
│   │   ├── httpClient.js       # HTTP client with retry logic
│   │   └── externalApiService.js # External API service
│   ├── utils/                  # Utility functions
│   │   ├── retry.js           # Retry logic utilities
│   │   ├── circuitBreaker.js  # Circuit breaker implementation
│   │   └── logger.js         # Logging utility
│   └── server.js              # Application entry point
├── logs/                       # Log files
├── package.json
├── .env.example
└── README.md
```

## Prerequisites

- Node.js (>= 16.0.0)
- npm or yarn

## Installation

1. **Install dependencies**:
   ```bash
   npm install
   ```

2. **Create a `.env` file** in the root directory:
   ```env
   NODE_ENV=development
   PORT=3000
   EXTERNAL_API_BASE_URL=https://jsonplaceholder.typicode.com
   EXTERNAL_API_TIMEOUT=10000
   EXTERNAL_API_RETRIES=3
   EXTERNAL_API_RETRY_DELAY=1000
   EXTERNAL_API_RETRY_BACKOFF=true
   CIRCUIT_BREAKER_THRESHOLD=5
   CIRCUIT_BREAKER_TIMEOUT=60000
   CIRCUIT_BREAKER_RESET_TIMEOUT=30000
   RATE_LIMIT_WINDOW_MS=900000
   RATE_LIMIT_MAX=100
   CORS_ORIGINS=http://localhost:3000,http://localhost:3001
   LOG_LEVEL=info
   LOG_FILE=logs/app.log
   ```

## Running the Application

### Development Mode
```bash
npm run dev
```

### Production Mode
```bash
npm start
```

The API will be available at `http://localhost:3000`

## API Endpoints

### Posts

- `GET /api/posts` - Get all posts (with optional filtering)
- `GET /api/posts/:id` - Get post by ID
- `POST /api/posts` - Create a post
- `PUT /api/posts/:id` - Update a post
- `DELETE /api/posts/:id` - Delete a post

### Users

- `GET /api/users` - Get all users
- `GET /api/users/:id` - Get user by ID

### Comments

- `GET /api/posts/:postId/comments` - Get comments for a post

### Health & Monitoring

- `GET /api/health/circuit-breaker` - Get circuit breaker status
- `GET /health` - Server health check

## Usage Examples

### 1. Get All Posts

```bash
curl -X GET "http://localhost:3000/api/posts?userId=1&limit=10"
```

### 2. Get Post by ID

```bash
curl -X GET http://localhost:3000/api/posts/1
```

### 3. Create a Post

```bash
curl -X POST http://localhost:3000/api/posts \
  -H "Content-Type: application/json" \
  -d '{
    "title": "My Post",
    "body": "Post content",
    "userId": 1
  }'
```

### 4. Get Users

```bash
curl -X GET http://localhost:3000/api/users
```

### 5. Get Comments for Post

```bash
curl -X GET http://localhost:3000/api/posts/1/comments
```

### 6. Check Circuit Breaker Status

```bash
curl -X GET http://localhost:3000/api/health/circuit-breaker
```

## Retry Logic

The service implements automatic retry with exponential backoff:

- **Max Retries**: Configurable (default: 3)
- **Base Delay**: Configurable (default: 1 second)
- **Exponential Backoff**: Enabled by default
- **Retry Conditions**:
  - Network errors (ECONNABORTED, ETIMEDOUT)
  - 5xx server errors
  - 429 rate limit errors
  - Does NOT retry 4xx client errors

### Retry Example

If a request fails:
1. Wait 1 second, retry
2. Wait 2 seconds, retry
3. Wait 4 seconds, retry
4. If all retries fail, throw error

## Circuit Breaker

The circuit breaker pattern prevents cascading failures:

### States

- **CLOSED**: Normal operation, requests pass through
- **OPEN**: Too many failures, requests rejected immediately
- **HALF_OPEN**: Testing if service recovered

### Behavior

- Opens after threshold failures (default: 5)
- Stays open for reset timeout (default: 30 seconds)
- Transitions to HALF_OPEN to test recovery
- Closes if test succeeds, reopens if it fails

### Configuration

- `CIRCUIT_BREAKER_THRESHOLD`: Failures before opening (default: 5)
- `CIRCUIT_BREAKER_TIMEOUT`: Time before attempting recovery (default: 60s)
- `CIRCUIT_BREAKER_RESET_TIMEOUT`: Time in OPEN state (default: 30s)

## Error Handling

The service handles errors gracefully:

### Error Types

1. **Network Errors**: Timeouts, connection refused
2. **HTTP Errors**: 4xx, 5xx status codes
3. **Circuit Breaker Errors**: Circuit is OPEN
4. **Retry Exhausted**: All retries failed

### Error Responses

```json
{
  "success": false,
  "message": "Error message",
  "stack": "..." // Only in development
}
```

### HTTP Status Codes

- `200` - Success
- `400` - Bad Request (invalid input)
- `404` - Not Found
- `429` - Too Many Requests (rate limited)
- `502` - Bad Gateway (external API error)
- `503` - Service Unavailable (circuit breaker open)
- `504` - Gateway Timeout (external API timeout)
- `500` - Internal Server Error

## Logging

Structured logs are written to:
- **Console**: All log levels in development
- **File**: `logs/app.log` with structured format

Log format:
```
[YYYY-MM-DDTHH:mm:ss.sssZ] [LEVEL] message
```

Example log entries:
```
[2024-01-01T12:00:00.000Z] [INFO] Retrieved 10 post(s) from external API
[2024-01-01T12:00:01.000Z] [WARN] Retry attempt 1/3 for GET /posts after 1000ms. Error: timeout
[2024-01-01T12:00:02.000Z] [ERROR] Circuit breaker http-https://jsonplaceholder.typicode.com opening after 5 failures
```

## Configuration

### External API Configuration

- `EXTERNAL_API_BASE_URL`: Base URL of external API
- `EXTERNAL_API_TIMEOUT`: Request timeout in milliseconds (default: 10s)
- `EXTERNAL_API_RETRIES`: Maximum retry attempts (default: 3)
- `EXTERNAL_API_RETRY_DELAY`: Base delay between retries in ms (default: 1s)
- `EXTERNAL_API_RETRY_BACKOFF`: Enable exponential backoff (default: true)

### Circuit Breaker Configuration

- `CIRCUIT_BREAKER_THRESHOLD`: Failures before opening circuit
- `CIRCUIT_BREAKER_TIMEOUT`: Time before attempting recovery
- `CIRCUIT_BREAKER_RESET_TIMEOUT`: Time circuit stays open

## Best Practices

1. **Monitor Circuit Breaker**: Check status regularly
2. **Adjust Retry Settings**: Based on external API characteristics
3. **Set Appropriate Timeouts**: Balance between responsiveness and reliability
4. **Log Everything**: Monitor retries and failures
5. **Handle Errors Gracefully**: Provide meaningful error messages
6. **Rate Limiting**: Protect external API from abuse

## Testing Failure Scenarios

### Simulate Timeout

Set a very low timeout:
```env
EXTERNAL_API_TIMEOUT=100
```

### Simulate Circuit Breaker

Make multiple requests to a failing endpoint to trigger circuit breaker.

### Monitor Retries

Check logs for retry attempts and backoff delays.

## Production Considerations

1. **Use Real External API**: Replace test API with production API
2. **Monitor Circuit Breaker**: Set up alerts when circuit opens
3. **Adjust Retry Settings**: Based on API characteristics
4. **Set Up Logging**: Use centralized logging (ELK, etc.)
5. **Add Authentication**: If external API requires it
6. **Use HTTPS**: Always use HTTPS for external APIs
7. **Cache Responses**: Consider caching for frequently accessed data

## License

MIT
