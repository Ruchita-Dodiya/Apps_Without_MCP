# Spring Boot Job Scheduler Service

A production-ready Spring Boot application that runs scheduled background jobs (cleanup, report generation) and exposes REST APIs to trigger jobs and check job status.

## Features

- **Scheduled Background Jobs**: Automatic execution of cleanup and report generation jobs
- **Manual Job Triggering**: REST API to trigger jobs on-demand
- **Job Status Tracking**: Track job execution status (PENDING, RUNNING, COMPLETED, FAILED, CANCELLED)
- **Job History**: View all job executions with filtering by type and status
- **Asynchronous Execution**: Jobs run asynchronously without blocking the API
- **Error Handling**: Comprehensive error handling with proper HTTP status codes
- **Database Persistence**: Job execution history stored in H2 database
- **Configurable Scheduling**: Configure job schedules via application properties

## Project Structure

```
src/main/java/com/example/jobscheduler/
├── JobSchedulerApplication.java    # Main application class
├── config/                         # Configuration classes
│   └── AsyncConfig.java           # Async executor configuration
├── controller/                     # REST controllers
│   ├── JobController.java         # Job management APIs
│   └── HealthController.java      # Health check endpoint
├── dto/                           # Data Transfer Objects
│   ├── JobExecutionDTO.java      # Job execution DTO
│   └── JobTriggerRequest.java    # Job trigger request DTO
├── entity/                        # JPA entities
│   └── JobExecution.java         # Job execution entity
├── model/                         # Enums and models
│   ├── JobStatus.java            # Job status enum
│   └── JobType.java              # Job type enum
├── repository/                    # Data access layer
│   └── JobExecutionRepository.java # Job execution repository
├── scheduler/                     # Scheduled tasks
│   └── ScheduledJobs.java        # Scheduled job definitions
├── service/                       # Business logic
│   ├── JobExecutionService.java  # Job execution management
│   ├── CleanupJobService.java    # Cleanup job implementation
│   └── ReportGenerationJobService.java # Report generation job
└── exception/                     # Exception handling
    └── GlobalExceptionHandler.java # Global exception handler
```

## Prerequisites

- Java 17 or higher
- Maven 3.6+

## Installation

1. **Build the project**:
   ```bash
   mvn clean install
   ```

2. **Run the application**:
   ```bash
   mvn spring-boot:run
   ```

The application will be available at `http://localhost:8080`

## Configuration

Edit `src/main/resources/application.properties`:

```properties
# Job Scheduling
job.cleanup.enabled=true
job.cleanup.schedule=0 0 2 * * ?  # Run at 2 AM daily
job.cleanup.retention-days=30

job.report.enabled=true
job.report.schedule=0 0 0 * * ?   # Run at midnight daily
job.report.output-directory=reports

# Thread Pool Configuration
job.executor.core-pool-size=5
job.executor.max-pool-size=10
job.executor.queue-capacity=100
```

### Cron Expression Format

The schedule uses Spring's cron expression format:
```
second minute hour day month weekday
```

Examples:
- `0 0 2 * * ?` - Every day at 2 AM
- `0 0 0 * * ?` - Every day at midnight
- `0 0 */6 * * ?` - Every 6 hours
- `0 0 0 * * MON` - Every Monday at midnight

## API Endpoints

### Job Management

#### Trigger a Job
```http
POST /api/jobs/trigger
Content-Type: application/json

{
  "jobType": "CLEANUP",
  "parameters": "optional json string"
}
```

**Response** (202 Accepted):
```json
{
  "id": 1,
  "jobType": "CLEANUP",
  "status": "PENDING",
  "startTime": "2024-01-01T10:00:00",
  "triggeredBy": "API"
}
```

#### Get Job Execution by ID
```http
GET /api/jobs/{id}
```

**Response** (200 OK):
```json
{
  "id": 1,
  "jobType": "CLEANUP",
  "status": "COMPLETED",
  "startTime": "2024-01-01T10:00:00",
  "endTime": "2024-01-01T10:05:00",
  "result": "Cleanup completed: Deleted 150 files, freed 1024000 bytes",
  "triggeredBy": "API"
}
```

#### Get All Job Executions
```http
GET /api/jobs
```

#### Get Jobs by Type
```http
GET /api/jobs/type/{jobType}
```

Job types: `CLEANUP`, `REPORT_GENERATION`, `CUSTOM`

#### Get Running Jobs
```http
GET /api/jobs/running
```

#### Get Latest Job by Type
```http
GET /api/jobs/latest/{jobType}
```

### Health Check

```http
GET /health
```

## Job Types

### 1. Cleanup Job (`CLEANUP`)

- **Purpose**: Clean up old temporary files and data
- **Scheduled**: Daily at 2 AM (configurable)
- **Functionality**:
  - Deletes temporary files older than retention period (default: 30 days)
  - Cleans up old job execution records
  - Returns summary of deleted files and freed space

### 2. Report Generation Job (`REPORT_GENERATION`)

- **Purpose**: Generate daily reports
- **Scheduled**: Daily at midnight (configurable)
- **Functionality**:
  - Generates job execution reports
  - Includes statistics and summaries
  - Saves reports to configured output directory

## Usage Examples

### Trigger Cleanup Job

```bash
curl -X POST http://localhost:8080/api/jobs/trigger \
  -H "Content-Type: application/json" \
  -d '{
    "jobType": "CLEANUP"
  }'
```

### Trigger Report Generation Job

```bash
curl -X POST http://localhost:8080/api/jobs/trigger \
  -H "Content-Type: application/json" \
  -d '{
    "jobType": "REPORT_GENERATION",
    "parameters": "{\"format\": \"json\"}"
  }'
```

### Check Job Status

```bash
curl http://localhost:8080/api/jobs/1
```

### Get All Cleanup Jobs

```bash
curl http://localhost:8080/api/jobs/type/CLEANUP
```

### Get Running Jobs

```bash
curl http://localhost:8080/api/jobs/running
```

## Job Status Flow

1. **PENDING**: Job created, waiting to start
2. **RUNNING**: Job is currently executing
3. **COMPLETED**: Job finished successfully
4. **FAILED**: Job encountered an error
5. **CANCELLED**: Job was cancelled (future feature)

## Error Handling

The API returns appropriate HTTP status codes:

- **200 OK**: Successful request
- **202 Accepted**: Job triggered successfully
- **400 Bad Request**: Invalid request (validation errors)
- **404 Not Found**: Job execution not found
- **500 Internal Server Error**: Server error

Error response format:
```json
{
  "timestamp": "2024-01-01T10:00:00",
  "status": 400,
  "error": "Bad Request",
  "message": "Job type is required",
  "fieldErrors": {
    "jobType": "Job type is required"
  }
}
```

## Database

The application uses H2 in-memory database by default. Job execution history is persisted and can be viewed via:

- H2 Console: `http://localhost:8080/h2-console`
  - JDBC URL: `jdbc:h2:mem:jobsdb`
  - Username: `sa`
  - Password: (empty)

## Logging

Logs are written to:
- **Console**: All log levels
- **File**: `logs/job-scheduler.log` (if configured)

Example log entry:
```
2024-01-01 10:00:00 - Starting cleanup job execution: 1
2024-01-01 10:05:00 - Cleanup job completed: Deleted 150 files, freed 1024000 bytes
```

## Production Considerations

1. **Database**: Replace H2 with PostgreSQL or MySQL for production
2. **Job Queue**: Consider using message queue (RabbitMQ, Kafka) for job distribution
3. **Monitoring**: Add metrics and monitoring (Prometheus, Grafana)
4. **Distributed Locking**: Use Redis or database locks for distributed environments
5. **Job Retry**: Implement retry mechanism for failed jobs
6. **Job Cancellation**: Add ability to cancel running jobs
7. **Job Scheduling UI**: Build a web UI for job management
8. **Notifications**: Add email/Slack notifications for job failures

## License

MIT
