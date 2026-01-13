# Spring Boot API Gateway

A production-ready Spring Boot API Gateway service with request rate limiting, request logging, header validation, and configurable limits per endpoint.

## Features

- **Request Rate Limiting**: Configurable rate limits per endpoint with sliding window
- **Request Logging**: Comprehensive request/response logging with configurable options
- **Header Validation**: Validate required headers before forwarding requests
- **Configurable Limits**: Per-endpoint rate limit configuration
- **Request Forwarding**: Proxy requests to backend services
- **CORS Support**: Configurable CORS settings
- **Error Handling**: Global exception handling with proper error responses

## Project Structure

```
src/main/java/com/example/gateway/
├── GatewayApplication.java          # Main application class
├── config/                          # Configuration classes
│   ├── GatewayProperties.java      # Gateway configuration properties
│   ├── RateLimitConfig.java        # Rate limit configuration
│   ├── CorsConfig.java             # CORS configuration
│   └── WebConfig.java              # Web MVC configuration
├── controller/                     # REST controllers
│   ├── GatewayController.java      # Main gateway proxy controller
│   └── HealthController.java       # Health check endpoints
├── filter/                         # Servlet filters
│   └── GatewayFilter.java         # Main gateway filter
├── service/                        # Business logic layer
│   ├── RateLimitService.java      # Rate limiting service
│   ├── RequestLoggingService.java # Request logging service
│   ├── HeaderValidationService.java # Header validation service
│   └── ProxyService.java          # Request forwarding service
└── exception/                      # Exception handling
    └── GlobalExceptionHandler.java # Global exception handler
```

## Prerequisites

- Java 17 or higher
- Maven 3.6+
- Backend service to proxy to (optional for testing)

## Installation

1. **Build the project**:
   ```bash
   mvn clean install
   ```

2. **Run the application**:
   ```bash
   mvn spring-boot:run
   ```

The gateway will be available at `http://localhost:8080`

## Configuration

Edit `src/main/resources/application.properties`:

```properties
# Backend service URL
gateway.backend.base-url=http://localhost:3000

# Default rate limiting
rate-limit.enabled=true
rate-limit.default-limit=100
rate-limit.default-window-seconds=60

# Endpoint-specific rate limits
gateway.rate-limit.endpoints./api/users=50:60
gateway.rate-limit.endpoints./api/posts=200:60
gateway.rate-limit.endpoints./api/auth/login=5:300

# Request logging
logging.request.enabled=true
logging.request.log-headers=true
logging.request.log-body=false

# Header validation
header-validation.enabled=true
header-validation.required-headers=Authorization
```

## Rate Limiting

### Default Limits

- **Default Limit**: 100 requests per 60 seconds per IP
- **Configurable**: Per-endpoint limits in `application.properties`

### Endpoint-Specific Limits

Configure in `application.properties`:
```properties
gateway.rate-limit.endpoints./api/users=50:60
gateway.rate-limit.endpoints./api/posts=200:60
gateway.rate-limit.endpoints./api/auth/login=5:300
```

Format: `endpoint=limit:windowSeconds`

### Rate Limit Headers

Responses include rate limit headers:
- `X-RateLimit-Limit`: Maximum requests allowed
- `X-RateLimit-Remaining`: Remaining requests in current window
- `X-RateLimit-Reset`: Unix timestamp when limit resets

### Rate Limit Exceeded

When rate limit is exceeded:
- HTTP Status: `429 Too Many Requests`
- Response body includes reset time
- Headers show current limit status

## Request Logging

The gateway logs all requests with:
- Timestamp
- HTTP method and URI
- Client IP address
- Request headers (configurable)
- Request body (configurable, truncated)
- Response status code
- Response time

### Logging Configuration

```properties
logging.request.enabled=true
logging.request.log-headers=true
logging.request.log-body=false
logging.request.max-body-length=1000
```

## Header Validation

Validate required headers before forwarding requests:

```properties
header-validation.enabled=true
header-validation.required-headers=Authorization,Content-Type
```

If required headers are missing:
- HTTP Status: `400 Bad Request`
- Error message indicates missing header

## Usage Examples

### 1. Forward Request Through Gateway

```bash
curl -X GET http://localhost:8080/api/users \
  -H "Authorization: Bearer YOUR_TOKEN"
```

The gateway will:
1. Validate headers
2. Check rate limits
3. Log the request
4. Forward to backend service
5. Return response with rate limit headers

### 2. Check Rate Limit Status

Rate limit headers in response:
```
X-RateLimit-Limit: 100
X-RateLimit-Remaining: 99
X-RateLimit-Reset: 1704067200
```

### 3. Rate Limit Exceeded Response

```json
{
  "error": "Rate limit exceeded",
  "message": "Too many requests. Try again after 45 seconds"
}
```

## API Endpoints

### Gateway Proxy

- `GET /api/**` - Forward GET requests
- `POST /api/**` - Forward POST requests
- `PUT /api/**` - Forward PUT requests
- `DELETE /api/**` - Forward DELETE requests
- `PATCH /api/**` - Forward PATCH requests

All requests to `/api/**` are proxied to the backend service.

### Health & Monitoring

- `GET /health` - Gateway health check
- `GET /actuator/gateway/stats` - Gateway statistics

## Request Flow

1. **Request arrives** at gateway
2. **Header Validation** - Check required headers
3. **Rate Limiting** - Check if within limits
4. **Request Logging** - Log request details
5. **Forward Request** - Proxy to backend service
6. **Response Logging** - Log response details
7. **Add Headers** - Add rate limit headers
8. **Return Response** - Send to client

## Configuration Examples

### High-Traffic Endpoint

```properties
gateway.rate-limit.endpoints./api/public/data=1000:60
```

### Sensitive Endpoint (Strict Limits)

```properties
gateway.rate-limit.endpoints./api/auth/login=5:300
gateway.rate-limit.endpoints./api/auth/register=3:600
```

### Disable Rate Limiting for Endpoint

Set limit to very high value:
```properties
gateway.rate-limit.endpoints./api/health=1000000:1
```

## Error Handling

The gateway handles errors gracefully:

- **400 Bad Request**: Header validation failed
- **429 Too Many Requests**: Rate limit exceeded
- **502 Bad Gateway**: Backend service error
- **500 Internal Server Error**: Gateway error

## Logging

Logs are written to:
- **Console**: All log levels
- **File**: `logs/gateway.log` (if configured)

Example log entry:
```
REQUEST: {timestamp=2024-01-01T12:00:00, method=GET, uri=/api/users, remoteAddr=127.0.0.1}
RESPONSE: {timestamp=2024-01-01T12:00:00.100, method=GET, uri=/api/users, statusCode=200, responseTime=100ms}
```

## Production Considerations

1. **Use Redis**: Enable Redis for distributed rate limiting
2. **Backend Health**: Implement backend health checks
3. **Circuit Breaker**: Add circuit breaker for backend failures
4. **Monitoring**: Set up metrics and monitoring
5. **Load Balancing**: Use multiple gateway instances
6. **SSL/TLS**: Use HTTPS in production
7. **Authentication**: Add API key or OAuth validation

## License

MIT
