# Go Asynchronous Task Processor

A production-ready Go service that processes tasks asynchronously using goroutines and channels, with REST APIs to submit tasks and check execution status.

## Features

- **Asynchronous Processing**: Tasks processed in background using goroutines
- **Worker Pool**: Configurable worker pool for concurrent task processing
- **Task Queue**: Channel-based task queue with configurable size
- **Task Status Tracking**: Track task status (pending, processing, completed, failed, cancelled)
- **Progress Tracking**: Real-time progress updates (0-100%)
- **Task Types**: Support for multiple task types (data processing, email sending, file upload, calculation)
- **REST APIs**: Submit tasks, check status, list tasks, cancel tasks
- **Structured Logging**: JSON-formatted logs with logrus
- **Graceful Shutdown**: Proper cleanup of workers and pending tasks

## Project Structure

```
.
├── main.go                          # Application entry point
├── go.mod                           # Go module definition
├── internal/
│   ├── config/                      # Configuration management
│   │   └── config.go
│   ├── models/                      # Data models
│   │   └── task.go
│   ├── service/                     # Business logic
│   │   └── task_processor.go
│   ├── handlers/                    # HTTP handlers
│   │   ├── task_handler.go
│   │   └── health.go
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

3. **Set environment variables** (optional):
   ```bash
   export PORT=8080
   export WORKER_COUNT=5
   export TASK_QUEUE_SIZE=100
   export TASK_TIMEOUT=5m
   export LOG_LEVEL=info
   ```

4. **Run the application**:
   ```bash
   go run main.go
   ```

## Configuration

### Environment Variables

- `PORT` - Server port (default: 8080)
- `WORKER_COUNT` - Number of worker goroutines (default: 5)
- `TASK_QUEUE_SIZE` - Maximum queue size (default: 100)
- `TASK_TIMEOUT` - Maximum task execution time (default: 5m)
- `LOG_LEVEL` - Logging level (debug, info, warn, error)

## API Endpoints

### Submit Task

```http
POST /api/tasks
Content-Type: application/json

{
  "type": "data_processing",
  "data": {
    "items": 100
  }
}
```

**Response** (202 Accepted):
```json
{
  "id": "550e8400-e29b-41d4-a716-446655440000",
  "type": "data_processing",
  "status": "pending",
  "data": {
    "items": 100
  },
  "progress": 0,
  "created_at": "2024-01-01T12:00:00Z"
}
```

### Get Task Status

```http
GET /api/tasks/{id}
```

**Response** (200 OK):
```json
{
  "id": "550e8400-e29b-41d4-a716-446655440000",
  "type": "data_processing",
  "status": "completed",
  "data": {
    "items": 100
  },
  "result": {
    "processed_items": 100,
    "message": "Data processing completed"
  },
  "progress": 100,
  "created_at": "2024-01-01T12:00:00Z",
  "started_at": "2024-01-01T12:00:01Z",
  "completed_at": "2024-01-01T12:00:10Z"
}
```

### Get All Tasks

```http
GET /api/tasks
GET /api/tasks?status=completed
```

### Cancel Task

```http
POST /api/tasks/{id}/cancel
```

### Health Check

```http
GET /health
```

## Task Types

### 1. Data Processing

Processes a batch of items with progress tracking.

```json
{
  "type": "data_processing",
  "data": {
    "items": 100
  }
}
```

### 2. Email Sending

Sends an email (simulated).

```json
{
  "type": "email_sending",
  "data": {
    "to": "user@example.com",
    "subject": "Test Email",
    "body": "Hello World"
  }
}
```

### 3. File Upload

Simulates file upload with progress tracking.

```json
{
  "type": "file_upload",
  "data": {
    "filename": "document.pdf",
    "size": 1024000
  }
}
```

### 4. Calculation

Performs calculations on an array of numbers.

```json
{
  "type": "calculation",
  "data": {
    "numbers": [10, 20, 30, 40, 50]
  }
}
```

## Task Status

- **pending**: Task submitted, waiting to be processed
- **processing**: Task is currently being processed
- **completed**: Task completed successfully
- **failed**: Task failed with error
- **cancelled**: Task was cancelled

## Usage Examples

### Submit Data Processing Task

```bash
curl -X POST http://localhost:8080/api/tasks \
  -H "Content-Type: application/json" \
  -d '{
    "type": "data_processing",
    "data": {
      "items": 50
    }
  }'
```

### Check Task Status

```bash
curl http://localhost:8080/api/tasks/550e8400-e29b-41d4-a716-446655440000
```

### Get All Completed Tasks

```bash
curl "http://localhost:8080/api/tasks?status=completed"
```

### Cancel Task

```bash
curl -X POST http://localhost:8080/api/tasks/550e8400-e29b-41d4-a716-446655440000/cancel
```

## Architecture

### Worker Pool Pattern

- Multiple worker goroutines process tasks concurrently
- Tasks are queued in a buffered channel
- Workers pull tasks from the queue and process them
- Configurable worker count for optimal performance

### Task Queue

- Buffered channel acts as task queue
- Prevents memory issues with unlimited task submission
- Returns error when queue is full

### Status Tracking

- Tasks stored in-memory map (can be extended to database)
- Thread-safe access with mutexes
- Real-time status and progress updates

## Structured Logging

All operations are logged in JSON format:

```json
{
  "level": "info",
  "msg": "Task submitted",
  "task_id": "550e8400-e29b-41d4-a716-446655440000",
  "task_type": "data_processing",
  "time": "2024-01-01T12:00:00Z"
}
```

## Error Handling

- **Queue Full**: Returns 503 Service Unavailable
- **Task Not Found**: Returns 404 Not Found
- **Invalid Request**: Returns 400 Bad Request
- **Task Timeout**: Task marked as failed after timeout

## Production Considerations

1. **Persistence**: Store tasks in database (PostgreSQL, MongoDB)
2. **Distributed Processing**: Use message queue (RabbitMQ, Kafka) for multiple instances
3. **Monitoring**: Add metrics and monitoring (Prometheus, Grafana)
4. **Retry Logic**: Implement retry for failed tasks
5. **Priority Queue**: Support task priorities
6. **Task Scheduling**: Add scheduled task support
7. **Result Storage**: Store large results in object storage
8. **Rate Limiting**: Add rate limiting for task submission
9. **Authentication**: Add API authentication
10. **Webhooks**: Notify external systems on task completion

## Building

```bash
# Build binary
go build -o task-processor main.go

# Run binary
./task-processor
```

## Testing

### Submit Multiple Tasks

```bash
for i in {1..10}; do
  curl -X POST http://localhost:8080/api/tasks \
    -H "Content-Type: application/json" \
    -d "{\"type\":\"calculation\",\"data\":{\"numbers\":[$i,$((i+1)),$((i+2))]}}"
done
```

### Monitor Task Progress

```bash
# Poll task status
while true; do
  curl http://localhost:8080/api/tasks/TASK_ID | jq '.status, .progress'
  sleep 1
done
```

## License

MIT
