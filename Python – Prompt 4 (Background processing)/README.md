# Python Background Task Processing Service

A production-ready background task processing service built with FastAPI and Celery, featuring task queue management, API endpoints, structured logging, and comprehensive error handling.

## Features

- **Task Queue Management**: Celery-based task queue with Redis backend
- **Background Task Processing**: Asynchronous task execution with progress tracking
- **API Endpoints**: RESTful API for triggering and managing tasks
- **Task Status Tracking**: Real-time task status monitoring with database persistence
- **Structured Logging**: Comprehensive logging with file rotation
- **Error Handling**: Robust error handling with retry mechanisms
- **Task Management**: Cancel, retry, and monitor tasks
- **Progress Tracking**: Real-time progress updates for long-running tasks

## Project Structure

```
.
├── app/
│   ├── __init__.py
│   ├── main.py                 # FastAPI application entry point
│   ├── config.py               # Configuration management
│   ├── celery_app.py          # Celery application configuration
│   ├── exceptions.py           # Custom exception handlers
│   ├── models/                 # Database models
│   │   ├── __init__.py
│   │   ├── database.py         # Database configuration
│   │   └── task.py             # Task model
│   ├── schemas/                # Pydantic schemas for validation
│   │   ├── __init__.py
│   │   └── task.py             # Task schemas
│   ├── services/               # Business logic layer
│   │   ├── __init__.py
│   │   └── task_service.py     # Task management service
│   ├── routes/                 # API routes
│   │   ├── __init__.py
│   │   └── tasks.py            # Task routes
│   ├── tasks/                  # Celery task definitions
│   │   ├── __init__.py
│   │   └── background_tasks.py # Background task implementations
│   └── utils/                  # Utility modules
│       ├── __init__.py
│       └── logger.py          # Structured logging utility
├── requirements.txt
└── README.md
```

## Prerequisites

- Python 3.8+
- Redis server (for Celery broker and result backend)

### Installing Redis

**Windows:**
- Download from [Redis for Windows](https://github.com/microsoftarchive/redis/releases)
- Or use WSL/Docker

**Linux:**
```bash
sudo apt-get install redis-server
sudo systemctl start redis
```

**macOS:**
```bash
brew install redis
brew services start redis
```

**Docker:**
```bash
docker run -d -p 6379:6379 redis:latest
```

## Installation

1. **Create a virtual environment**:
   ```bash
   python -m venv venv
   ```

2. **Activate the virtual environment**:
   - On Windows:
     ```bash
     venv\Scripts\activate
     ```
   - On Linux/Mac:
     ```bash
     source venv/bin/activate
     ```

3. **Install dependencies**:
   ```bash
   pip install -r requirements.txt
   ```

## Configuration

Create a `.env` file in the root directory:

```env
# Application
APP_NAME=Background Task Service
APP_VERSION=1.0.0
DEBUG=False

# Database
DATABASE_URL=sqlite:///./app.db

# Celery Configuration
CELERY_BROKER_URL=redis://localhost:6379/0
CELERY_RESULT_BACKEND=redis://localhost:6379/0
CELERY_TASK_SERIALIZER=json
CELERY_RESULT_SERIALIZER=json
CELERY_TASK_TIME_LIMIT=300
CELERY_TASK_SOFT_TIME_LIMIT=240

# Task Configuration
MAX_RETRIES=3
RETRY_DELAY=60
TASK_RESULT_EXPIRES=3600

# CORS
CORS_ORIGINS=["*"]

# Logging
LOG_LEVEL=INFO
LOG_FILE=app.log
```

## Running the Application

### 1. Start Redis

Make sure Redis is running:
```bash
redis-cli ping
# Should return: PONG
```

### 2. Start Celery Worker

In a separate terminal, start the Celery worker:
```bash
celery -A app.celery_app worker --loglevel=info
```

### 3. Start the API Server

In another terminal, start the FastAPI server:
```bash
uvicorn app.main:app --reload
```

The API will be available at:
- API: http://localhost:8000
- Interactive API docs: http://localhost:8000/docs
- Alternative docs: http://localhost:8000/redoc

## API Endpoints

### Trigger Tasks

- `POST /tasks/process-data` - Trigger data processing task
- `POST /tasks/send-email` - Trigger email sending task
- `POST /tasks/generate-report` - Trigger report generation task
- `POST /tasks/cleanup` - Trigger data cleanup task

### Manage Tasks

- `GET /tasks/{task_id}` - Get task status
- `GET /tasks` - List all tasks (with filtering)
- `DELETE /tasks/{task_id}` - Cancel a task
- `POST /tasks/{task_id}/retry` - Retry a failed task

## Usage Examples

### 1. Trigger a Data Processing Task

```bash
curl -X POST "http://localhost:8000/tasks/process-data" \
  -H "Content-Type: application/json" \
  -d '{
    "data": {
      "items": [1, 2, 3, 4, 5],
      "operation": "sum"
    },
    "delay": 5
  }'
```

Response:
```json
{
  "task_id": "abc123-def456-ghi789",
  "task_name": "process_data",
  "status": "PENDING",
  "message": "Task created successfully"
}
```

### 2. Check Task Status

```bash
curl -X GET "http://localhost:8000/tasks/abc123-def456-ghi789"
```

Response:
```json
{
  "task_id": "abc123-def456-ghi789",
  "task_name": "process_data",
  "status": "STARTED",
  "progress": 50,
  "created_at": "2024-01-01T12:00:00",
  "started_at": "2024-01-01T12:00:01",
  "completed_at": null,
  "retries": 0,
  "celery_state": "PROGRESS",
  "ready": false,
  "successful": null,
  "result": null,
  "error": null
}
```

### 3. Trigger Email Task

```bash
curl -X POST "http://localhost:8000/tasks/send-email" \
  -H "Content-Type: application/json" \
  -d '{
    "to": "user@example.com",
    "subject": "Test Email",
    "body": "This is a test email"
  }'
```

### 4. Generate Report

```bash
curl -X POST "http://localhost:8000/tasks/generate-report" \
  -H "Content-Type: application/json" \
  -d '{
    "report_type": "sales",
    "filters": {
      "start_date": "2024-01-01",
      "end_date": "2024-01-31"
    }
  }'
```

### 5. List All Tasks

```bash
curl -X GET "http://localhost:8000/tasks?skip=0&limit=10&status_filter=SUCCESS"
```

### 6. Cancel a Task

```bash
curl -X DELETE "http://localhost:8000/tasks/abc123-def456-ghi789"
```

### 7. Retry a Failed Task

```bash
curl -X POST "http://localhost:8000/tasks/abc123-def456-ghi789/retry"
```

## Task Status

Tasks can have the following statuses:
- **PENDING**: Task is queued and waiting to be processed
- **STARTED**: Task has started execution
- **SUCCESS**: Task completed successfully
- **FAILURE**: Task failed with an error
- **RETRY**: Task is being retried after a failure
- **REVOKED**: Task was cancelled

## Available Background Tasks

### 1. process_data
Processes data with optional delay to simulate processing time.

**Parameters:**
- `data`: Dictionary containing data to process
- `delay`: Optional delay in seconds (0-300)

### 2. send_email
Sends an email (simulated).

**Parameters:**
- `to`: Recipient email address
- `subject`: Email subject
- `body`: Email body

### 3. generate_report
Generates a report with progress tracking.

**Parameters:**
- `report_type`: Type of report to generate
- `filters`: Optional filters dictionary

### 4. cleanup_old_data
Cleans up old data with progress tracking.

**Parameters:**
- `days`: Number of days of data to keep (1-365)

## Adding New Tasks

To add a new background task:

1. **Define the task** in `app/tasks/background_tasks.py`:

```python
@celery_app.task(bind=True, base=DatabaseTask, name="my_new_task")
def my_new_task(self, param1: str, param2: int) -> Dict[str, Any]:
    """My new background task."""
    task_id = self.request.id
    logger.info(f"Starting my_new_task {task_id}")
    
    # Your task logic here
    result = {"status": "completed", "data": "..."}
    
    return result
```

2. **Create a schema** in `app/schemas/task.py`:

```python
class MyNewTaskRequest(BaseModel):
    param1: str
    param2: int
```

3. **Add an endpoint** in `app/routes/tasks.py`:

```python
@router.post("/my-new-task", response_model=TaskResponse)
async def trigger_my_new_task(
    request: MyNewTaskRequest,
    db: Session = Depends(get_db)
):
    result = my_new_task.delay(request.param1, request.param2)
    task = TaskService.create_task_record(db, result.id, "my_new_task")
    return TaskResponse(task_id=result.id, task_name="my_new_task", ...)
```

## Monitoring Tasks

### Using Celery Flower (Optional)

Install Flower for web-based monitoring:
```bash
pip install flower
celery -A app.celery_app flower
```

Access at: http://localhost:5555

### Using API

The API provides comprehensive task monitoring:
- Real-time status updates
- Progress tracking
- Error information
- Retry counts
- Execution timestamps

## Logging

Structured logs are written to:
- **Console**: INFO level and above
- **File**: `app.log` (DEBUG level and above, if configured) with rotation

Log format:
```
YYYY-MM-DD HH:MM:SS | LEVEL     | logger | function:line | message
```

## Error Handling

The service includes comprehensive error handling:
- **Task failures**: Automatically logged and stored in database
- **Retry mechanism**: Configurable retry with exponential backoff
- **Time limits**: Hard and soft time limits for task execution
- **Graceful shutdown**: Tasks can be cancelled safely

## Database

The application uses SQLite by default. The `tasks` table stores:
- Task ID (Celery task ID)
- Task name
- Status
- Progress (0-100)
- Result data
- Error messages
- Timestamps (created, started, completed)
- Retry count

To use PostgreSQL or MySQL:
```env
DATABASE_URL=postgresql://user:password@localhost/dbname
```

## Production Considerations

1. **Use a proper database**: Replace SQLite with PostgreSQL/MySQL
2. **Configure Redis persistence**: Set up Redis persistence for reliability
3. **Set up monitoring**: Use Flower or similar tools
4. **Configure logging**: Set up centralized logging (ELK, etc.)
5. **Use process manager**: Use systemd, supervisor, or similar
6. **Set up alerts**: Monitor task failures and queue length
7. **Scale workers**: Run multiple Celery workers for high throughput

## Troubleshooting

### Celery worker not connecting

- Check Redis is running: `redis-cli ping`
- Verify `CELERY_BROKER_URL` in `.env`
- Check worker logs for connection errors

### Tasks not executing

- Ensure Celery worker is running
- Check worker logs for errors
- Verify task is registered: `celery -A app.celery_app inspect registered`

### Tasks failing immediately

- Check task code for errors
- Review worker logs
- Verify database connection

## License

This project is open source and available for use.
