# Go Rate Limiter API

A production-ready Go REST API with per-client IP rate limiting, including middleware, configurable limits, and proper error responses.

## Features

- **IP-Based Rate Limiting**: Track and limit requests per client IP address
- **Configurable Limits**: Set request limits and time windows via environment variables
- **Rate Limit Middleware**: Automatic rate limiting on protected routes
- **Proper Error Responses**: HTTP 429 with rate limit headers and retry information
- **Rate Limit Headers**: Standard headers (X-RateLimit-Limit, X-RateLimit-Remaining, X-RateLimit-Reset)
- **Automatic Cleanup**: Background goroutine to clean up inactive clients
- **Structured Logging**: JSON-formatted logs with logrus
- **IP Detection**: Supports X-Forwarded-For and X-Real-IP headers for proxy scenarios

## Project Structure

```
.
├── main.go                          # Application entry point
├── go.mod                           # Go module definition
├── internal/
│   ├── config/                      # Configuration management
│   │   └── config.go
│   ├── models/                      # Data models
│   │   └── user.go
│   ├── service/                     # Business logic
│   │   └── rate_limiter.go
│   ├── handlers/                    # HTTP handlers
│   │   ├── api_handler.go
│   │   └── health.go
│   └── middleware/                  # HTTP middleware
│       ├── rate_limit_middleware.go
│       └── logging_middleware.go
└── README.md
```

## Prerequisites

- Go 1.21 or higher

## Installation

1. **Clone or download the project**

2. **Install dependencies**:
   ```bash
   go mod download
   ```

3. **Set environment variables** (optional):
   ```bash
   export PORT=8080
   export RATE_LIMIT_ENABLED=true
   export RATE_LIMIT_REQUESTS=100
   export RATE_LIMIT_WINDOW=1m
   export CLEANUP_INTERVAL=5m
   export LOG_LEVEL=info
   ```

4. **Run the application**:
   ```bash
   go run main.go
   ```

## Configuration

### Environment Variables

- `PORT` - Server port (default: 8080)
- `RATE_LIMIT_ENABLED` - Enable/disable rate limiting (default: true)
- `RATE_LIMIT_REQUESTS` - Maximum requests per window (default: 100)
- `RATE_LIMIT_WINDOW` - Time window for rate limit (default: 1m)
- `CLEANUP_INTERVAL` - Interval for cleaning inactive clients (default: 5m)
- `LOG_LEVEL` - Logging level (debug, info, warn, error)

### Example Configuration

```bash
# Allow 50 requests per minute
export RATE_LIMIT_REQUESTS=50
export RATE_LIMIT_WINDOW=1m

# Allow 1000 requests per hour
export RATE_LIMIT_REQUESTS=1000
export RATE_LIMIT_WINDOW=1h

# Disable rate limiting
export RATE_LIMIT_ENABLED=false
```

## API Endpoints

### Health Check (No Rate Limiting)

```http
GET /health
```

**Response** (200 OK):
```json
{
  "status": "healthy"
}
```

### User Management (Rate Limited)

#### Get All Users
```http
GET /api/users
```

#### Get User by ID
```http
GET /api/users/{id}
```

#### Create User
```http
POST /api/users
Content-Type: application/json

{
  "name": "John Doe",
  "email": "john@example.com"
}
```

#### Update User
```http
PUT /api/users/{id}
Content-Type: application/json

{
  "name": "Jane Doe",
  "email": "jane@example.com"
}
```

#### Delete User
```http
DELETE /api/users/{id}
```

## Rate Limiting

### Rate Limit Headers

All responses include rate limit headers:

- `X-RateLimit-Limit`: Maximum requests allowed
- `X-RateLimit-Remaining`: Remaining requests in current window
- `X-RateLimit-Reset`: Unix timestamp when limit resets

### Rate Limit Exceeded Response

When rate limit is exceeded, the API returns:

**Status Code**: `429 Too Many Requests`

**Response Body**:
```json
{
  "error": "Rate limit exceeded",
  "message": "Too many requests. Please try again later.",
  "retry_after": 45
}
```

**Headers**:
```
X-RateLimit-Limit: 100
X-RateLimit-Remaining: 0
X-RateLimit-Reset: 1704067200
```

## Usage Examples

### Successful Request

```bash
curl http://localhost:8080/api/users
```

**Response Headers**:
```
X-RateLimit-Limit: 100
X-RateLimit-Remaining: 99
X-RateLimit-Reset: 1704067200
```

### Rate Limit Exceeded

```bash
# Make 101 requests quickly
for i in {1..101}; do
  curl http://localhost:8080/api/users
done
```

**Response** (429):
```json
{
  "error": "Rate limit exceeded",
  "message": "Too many requests. Please try again later.",
  "retry_after": 45
}
```

### Create User

```bash
curl -X POST http://localhost:8080/api/users \
  -H "Content-Type: application/json" \
  -d '{
    "name": "John Doe",
    "email": "john@example.com"
  }'
```

## IP Detection

The rate limiter detects client IP from:

1. `X-Forwarded-For` header (for proxies/load balancers)
2. `X-Real-IP` header (for reverse proxies)
3. `RemoteAddr` (direct connection)

### Behind a Proxy

If your API is behind a proxy or load balancer, ensure the proxy forwards the client IP:

```nginx
proxy_set_header X-Forwarded-For $proxy_add_x_forwarded_for;
proxy_set_header X-Real-IP $remote_addr;
```

## Rate Limiting Algorithm

The rate limiter uses a **sliding window** algorithm:

1. Each client IP has its own request counter
2. Requests are tracked with timestamps
3. Only requests within the time window are counted
4. When limit is exceeded, requests are rejected with 429 status
5. Inactive clients are automatically cleaned up

### Example

With limit of 100 requests per minute:
- Request 1-100: Allowed (Remaining: 99, 98, ..., 0)
- Request 101: Rejected (429 Too Many Requests)
- After 1 minute: Window resets, requests allowed again

## Structured Logging

All requests are logged in JSON format:

```json
{
  "level": "info",
  "msg": "HTTP request",
  "method": "GET",
  "path": "/api/users",
  "status_code": 200,
  "duration_ms": 5,
  "ip": "127.0.0.1",
  "time": "2024-01-01T12:00:00Z"
}
```

Rate limit violations are logged as warnings:

```json
{
  "level": "warn",
  "msg": "Rate limit exceeded",
  "ip": "127.0.0.1",
  "path": "/api/users",
  "method": "GET",
  "limit": 100,
  "remaining": 0,
  "time": "2024-01-01T12:00:00Z"
}
```

## Performance Considerations

- **In-Memory Storage**: Rate limit data is stored in memory for fast access
- **Automatic Cleanup**: Inactive clients are cleaned up periodically
- **Thread-Safe**: Uses mutexes for concurrent access
- **Low Overhead**: Minimal performance impact on requests

## Production Considerations

1. **Distributed Rate Limiting**: For multiple server instances, use Redis or similar
2. **IP Whitelisting**: Add ability to whitelist IPs from rate limiting
3. **Per-Endpoint Limits**: Configure different limits for different endpoints
4. **Rate Limit Bypass**: Add API key authentication for bypassing limits
5. **Monitoring**: Set up monitoring and alerting for rate limit violations
6. **Logging**: Centralized logging (ELK, Loki, etc.)
7. **Metrics**: Export metrics (Prometheus, etc.)
8. **HTTPS**: Always use HTTPS in production
9. **Load Testing**: Test rate limiting under load
10. **Documentation**: Document rate limits in API documentation

## Building

```bash
# Build binary
go build -o rate-limiter main.go

# Run binary
./rate-limiter
```

## Testing Rate Limits

### Test with curl

```bash
# Make multiple requests
for i in {1..105}; do
  echo "Request $i:"
  curl -i http://localhost:8080/api/users 2>/dev/null | grep -E "(HTTP|X-RateLimit)"
  sleep 0.1
done
```

### Test with Apache Bench

```bash
ab -n 200 -c 10 http://localhost:8080/api/users
```

## License

MIT
