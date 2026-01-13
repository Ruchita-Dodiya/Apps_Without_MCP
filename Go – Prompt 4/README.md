# Go Configuration Service

A production-ready Go backend that loads configuration from files and environment variables, with health-check and readiness endpoints.

## Features

- **Configuration Loading**: Load from YAML files and environment variables
- **Environment Variable Override**: Environment variables override file configuration
- **Health Check Endpoint**: Basic health check endpoint
- **Readiness Endpoint**: Checks service readiness with dependency validation
- **Liveness Endpoint**: Liveness probe for Kubernetes
- **Configuration Validation**: Validates required configuration values
- **Structured Logging**: JSON-formatted logs with logrus
- **Safe Configuration Exposure**: API endpoint to view configuration (without sensitive data)

## Project Structure

```
.
├── main.go                          # Application entry point
├── go.mod                           # Go module definition
├── config.yaml                      # Configuration file
├── config.example.yaml              # Example configuration file
├── internal/
│   ├── config/                      # Configuration management
│   │   └── config.go
│   ├── service/                     # Business logic
│   │   └── health_service.go
│   ├── handlers/                    # HTTP handlers
│   │   ├── health_handler.go
│   │   └── api_handler.go
│   └── middleware/                  # HTTP middleware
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

3. **Configure the service**:
   - Copy `config.example.yaml` to `config.yaml`
   - Edit `config.yaml` with your settings
   - Or set environment variables

4. **Run the application**:
   ```bash
   go run main.go
   ```

## Configuration

### Configuration File (config.yaml)

```yaml
app_name: Config Service
environment: development
port: "8080"
log_level: info

database:
  host: localhost
  port: 3306
  username: root
  password: ""
  name: app_db
  enabled: false

redis:
  host: localhost
  port: 6379
  password: ""
  enabled: false

features:
  feature_a: false
  feature_b: true
```

### Environment Variables

Environment variables override file configuration:

```bash
export APP_NAME="My Service"
export PORT=8080
export ENVIRONMENT=production
export LOG_LEVEL=debug

# Database
export DB_HOST=localhost
export DB_PORT=3306
export DB_USER=root
export DB_PASSWORD=secret
export DB_NAME=myapp
export DB_ENABLED=true

# Redis
export REDIS_HOST=localhost
export REDIS_PORT=6379
export REDIS_PASSWORD=secret
export REDIS_ENABLED=true

# Features
export FEATURE_A=true
export FEATURE_B=false
```

### Configuration Priority

1. **Environment Variables** (highest priority)
2. **Configuration File** (config.yaml)
3. **Default Values** (lowest priority)

## API Endpoints

### Health Check

```http
GET /health
```

**Response** (200 OK):
```json
{
  "status": "healthy",
  "timestamp": "2024-01-01T12:00:00Z"
}
```

### Readiness Check

```http
GET /ready
```

**Response** (200 OK - Ready):
```json
{
  "status": "ready",
  "timestamp": "2024-01-01T12:00:00Z",
  "checks": {
    "database": "ready",
    "redis": "ready"
  }
}
```

**Response** (503 Service Unavailable - Not Ready):
```json
{
  "status": "not_ready",
  "timestamp": "2024-01-01T12:00:00Z",
  "checks": {
    "database": "not_ready",
    "redis": "ready"
  }
}
```

### Liveness Check

```http
GET /live
```

**Response** (200 OK):
```json
{
  "status": "alive",
  "timestamp": "2024-01-01T12:00:00Z"
}
```

### Get Service Info

```http
GET /api/info
```

**Response** (200 OK):
```json
{
  "app_name": "Config Service",
  "environment": "development",
  "version": "1.0.0",
  "features": {
    "feature_a": false,
    "feature_b": true
  }
}
```

### Get Configuration

```http
GET /api/config
```

**Response** (200 OK):
```json
{
  "app_name": "Config Service",
  "environment": "development",
  "port": "8080",
  "log_level": "info",
  "database": {
    "host": "localhost",
    "port": 3306,
    "name": "app_db",
    "enabled": false
  },
  "redis": {
    "host": "localhost",
    "port": 6379,
    "enabled": false
  },
  "features": {
    "feature_a": false,
    "feature_b": true
  }
}
```

## Usage Examples

### Health Check

```bash
curl http://localhost:8080/health
```

### Readiness Check

```bash
curl http://localhost:8080/ready
```

### Liveness Check

```bash
curl http://localhost:8080/live
```

### Get Service Info

```bash
curl http://localhost:8080/api/info
```

### Get Configuration

```bash
curl http://localhost:8080/api/config
```

## Health Check Types

### Health Check (`/health`)

- **Purpose**: Basic service health
- **Status Codes**:
  - `200 OK`: Service is healthy
  - `503 Service Unavailable`: Service is unhealthy
- **Use Case**: General health monitoring

### Readiness Check (`/ready`)

- **Purpose**: Check if service is ready to accept traffic
- **Status Codes**:
  - `200 OK`: Service is ready
  - `503 Service Unavailable`: Service is not ready
- **Checks**:
  - Database connectivity (if enabled)
  - Redis connectivity (if enabled)
- **Use Case**: Kubernetes readiness probe, load balancer health checks

### Liveness Check (`/live`)

- **Purpose**: Check if service is alive
- **Status Codes**:
  - `200 OK`: Service is alive
- **Use Case**: Kubernetes liveness probe

## Configuration File Location

By default, the service looks for `config.yaml` in the current directory.

To use a different file:

```bash
export CONFIG_FILE=/path/to/config.yaml
go run main.go
```

## Readiness Checks

The readiness endpoint checks:

1. **Database**: TCP connection to database host:port (if enabled)
2. **Redis**: TCP connection to Redis host:port (if enabled)

If a dependency is disabled in configuration, it's marked as "disabled" and doesn't affect readiness.

## Structured Logging

All operations are logged in JSON format:

```json
{
  "level": "info",
  "msg": "Configuration loaded",
  "port": "8080",
  "env": "development",
  "app_name": "Config Service",
  "time": "2024-01-01T12:00:00Z"
}
```

## Kubernetes Integration

### Health Check Probes

```yaml
apiVersion: v1
kind: Pod
spec:
  containers:
  - name: app
    image: myapp:latest
    livenessProbe:
      httpGet:
        path: /live
        port: 8080
      initialDelaySeconds: 30
      periodSeconds: 10
    readinessProbe:
      httpGet:
        path: /ready
        port: 8080
      initialDelaySeconds: 5
      periodSeconds: 5
```

## Production Considerations

1. **Sensitive Data**: Never commit `config.yaml` with passwords
2. **Environment Variables**: Use secrets management for sensitive values
3. **Configuration Validation**: Add more validation rules as needed
4. **Configuration Reload**: Consider adding hot-reload capability
5. **Multiple Config Files**: Support environment-specific config files
6. **Configuration Encryption**: Encrypt sensitive configuration values
7. **Monitoring**: Add metrics and monitoring
8. **Logging**: Centralized logging (ELK, Loki, etc.)
9. **Health Check Dependencies**: Add more dependency checks as needed
10. **Configuration API**: Add authentication for configuration endpoint

## Building

```bash
# Build binary
go build -o config-service main.go

# Run binary
./config-service
```

## Testing

### Test Health Endpoints

```bash
# Health check
curl http://localhost:8080/health

# Readiness check
curl http://localhost:8080/ready

# Liveness check
curl http://localhost:8080/live
```

### Test Configuration Loading

```bash
# With config file
CONFIG_FILE=config.yaml go run main.go

# With environment variables only
APP_NAME="Test Service" PORT=9090 go run main.go
```

## License

MIT
