# Go Session Manager Service

A production-ready Go backend service for managing user sessions with token-based authentication, including middleware, expiration handling, and structured logging.

## Features

- **Token-Based Authentication**: JWT access tokens and refresh tokens
- **Session Management**: Create, validate, refresh, and delete sessions
- **Authentication Middleware**: Protect routes with token validation
- **Expiration Handling**: Automatic cleanup of expired sessions
- **Structured Logging**: JSON-formatted logs with logrus
- **Password Hashing**: Secure password storage with bcrypt
- **Database Persistence**: MySQL/MariaDB with GORM
- **Graceful Shutdown**: Proper server shutdown handling

## Project Structure

```
.
├── main.go                          # Application entry point
├── go.mod                           # Go module definition
├── internal/
│   ├── config/                      # Configuration management
│   │   └── config.go
│   ├── models/                      # Data models
│   │   ├── user.go
│   │   └── session.go
│   ├── repository/                  # Data access layer
│   │   ├── database.go
│   │   ├── session_repository.go
│   │   └── user_repository.go
│   ├── service/                     # Business logic
│   │   ├── session_service.go
│   │   └── token_service.go
│   ├── handlers/                    # HTTP handlers
│   │   ├── auth_handler.go
│   │   ├── session_handler.go
│   │   └── health.go
│   └── middleware/                  # HTTP middleware
│       ├── auth_middleware.go
│       └── logging_middleware.go
└── README.md
```

## Prerequisites

- Go 1.21 or higher
- MySQL 5.7+ or MariaDB 10.3+
- Make (optional, for convenience)

## Installation

1. **Clone or download the project**

2. **Install dependencies**:
   ```bash
   go mod download
   ```

3. **Set up database**:
   ```sql
   CREATE DATABASE session_manager CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
   ```

4. **Configure environment variables**:
   ```bash
   export PORT=8080
   export DATABASE_URL="root:password@tcp(localhost:3306)/session_manager?charset=utf8mb4&parseTime=True&loc=Local"
   export JWT_SECRET="your-secret-key-change-in-production"
   export JWT_EXPIRATION="15m"
   export REFRESH_EXPIRATION="168h"
   export SESSION_EXPIRATION="24h"
   export CLEANUP_INTERVAL="1h"
   export LOG_LEVEL="info"
   ```

5. **Run the application**:
   ```bash
   go run main.go
   ```

## Configuration

### Environment Variables

- `PORT` - Server port (default: 8080)
- `DATABASE_URL` - MySQL connection string
- `JWT_SECRET` - Secret key for JWT signing
- `JWT_EXPIRATION` - Access token expiration (default: 15m)
- `REFRESH_EXPIRATION` - Refresh token expiration (default: 168h / 7 days)
- `SESSION_EXPIRATION` - Session expiration (default: 24h)
- `CLEANUP_INTERVAL` - Interval for cleaning expired sessions (default: 1h)
- `LOG_LEVEL` - Logging level (debug, info, warn, error)

## API Endpoints

### Authentication

#### Register User
```http
POST /api/auth/register
Content-Type: application/json

{
  "username": "johndoe",
  "email": "john@example.com",
  "password": "password123"
}
```

**Response** (201 Created):
```json
{
  "access_token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...",
  "refresh_token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...",
  "user": {
    "id": 1,
    "username": "johndoe",
    "email": "john@example.com"
  }
}
```

#### Login
```http
POST /api/auth/login
Content-Type: application/json

{
  "email": "john@example.com",
  "password": "password123"
}
```

#### Refresh Token
```http
POST /api/auth/refresh
Content-Type: application/json

{
  "refresh_token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9..."
}
```

### Sessions (Protected)

#### Get Current User
```http
GET /api/auth/me
Authorization: Bearer {access_token}
```

#### Get All Sessions
```http
GET /api/sessions
Authorization: Bearer {access_token}
```

#### Get Session by ID
```http
GET /api/sessions/{id}
Authorization: Bearer {access_token}
```

#### Get Current Session
```http
GET /api/sessions/current
Authorization: Bearer {access_token}
```

#### Delete Session
```http
DELETE /api/sessions/{id}
Authorization: Bearer {access_token}
```

#### Logout (Delete Current Session)
```http
DELETE /api/sessions/current
Authorization: Bearer {access_token}
```

### Health Check

```http
GET /health
```

## Usage Examples

### Register a User

```bash
curl -X POST http://localhost:8080/api/auth/register \
  -H "Content-Type: application/json" \
  -d '{
    "username": "johndoe",
    "email": "john@example.com",
    "password": "password123"
  }'
```

### Login

```bash
curl -X POST http://localhost:8080/api/auth/login \
  -H "Content-Type: application/json" \
  -d '{
    "email": "john@example.com",
    "password": "password123"
  }'
```

### Get Current User

```bash
curl http://localhost:8080/api/auth/me \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN"
```

### Refresh Token

```bash
curl -X POST http://localhost:8080/api/auth/refresh \
  -H "Content-Type: application/json" \
  -d '{
    "refresh_token": "YOUR_REFRESH_TOKEN"
  }'
```

### Get All Sessions

```bash
curl http://localhost:8080/api/sessions \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN"
```

### Logout

```bash
curl -X DELETE http://localhost:8080/api/sessions/current \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN"
```

## Token Structure

### Access Token Claims
```json
{
  "user_id": 1,
  "session_id": 1,
  "exp": 1234567890,
  "iat": 1234567800
}
```

### Token Expiration
- **Access Token**: 15 minutes (configurable)
- **Refresh Token**: 7 days (configurable)
- **Session**: 24 hours (configurable)

## Session Expiration

Sessions are automatically cleaned up:
- Expired sessions are marked as inactive
- Cleanup runs at configured interval (default: 1 hour)
- Both access token and refresh token expiration are checked

## Structured Logging

All logs are in JSON format:

```json
{
  "level": "info",
  "msg": "Session created",
  "user_id": 1,
  "session_id": 1,
  "ip_address": "127.0.0.1",
  "time": "2024-01-01T12:00:00Z"
}
```

### Log Levels
- **DEBUG**: Detailed debugging information
- **INFO**: General informational messages
- **WARN**: Warning messages
- **ERROR**: Error messages

## Security Features

- **Password Hashing**: bcrypt with default cost
- **JWT Tokens**: HMAC-SHA256 signing
- **Token Validation**: Signature and expiration checks
- **Session Isolation**: Users can only access their own sessions
- **Automatic Cleanup**: Expired sessions are automatically removed

## Database Schema

### Users Table
- `id` - Primary key
- `username` - Unique username
- `email` - Unique email
- `password` - Hashed password
- `created_at` - Timestamp
- `updated_at` - Timestamp

### Sessions Table
- `id` - Primary key
- `user_id` - Foreign key to users
- `token` - Access token (unique)
- `refresh_token` - Refresh token (unique)
- `expires_at` - Access token expiration
- `refresh_expires_at` - Refresh token expiration
- `ip_address` - Client IP address
- `user_agent` - Client user agent
- `is_active` - Session active status
- `created_at` - Timestamp
- `updated_at` - Timestamp

## Production Considerations

1. **Environment Variables**: Use secure secret management
2. **JWT Secret**: Use a strong, random secret key
3. **HTTPS**: Always use HTTPS in production
4. **Database**: Use connection pooling and proper indexing
5. **Rate Limiting**: Add rate limiting to prevent abuse
6. **Monitoring**: Set up monitoring and alerting
7. **Backup**: Regular database backups
8. **Logging**: Centralized logging (ELK, Loki, etc.)
9. **Token Rotation**: Consider implementing token rotation
10. **Session Storage**: Consider Redis for distributed sessions

## Building

```bash
# Build binary
go build -o session-manager main.go

# Run binary
./session-manager
```

## Testing

```bash
# Run tests
go test ./...

# Run with coverage
go test -cover ./...
```

## License

MIT
