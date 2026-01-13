# Spring Boot File Processor Service

A production-ready Spring Boot service that processes uploaded CSV and JSON files with validation, error handling, and status tracking.

## Features

- **File Upload**: Upload CSV or JSON files via REST API
- **Structure Validation**: Validates file structure and required fields
- **Error Handling**: Comprehensive error handling with detailed error messages
- **Status Tracking**: Track file processing status (PENDING, PROCESSING, COMPLETED, FAILED)
- **Result Storage**: Store processing results and individual record validation errors
- **Asynchronous Processing**: Files are processed asynchronously without blocking the API
- **Database Persistence**: Processing records and results stored in H2 database
- **REST APIs**: APIs to upload files and check processing status

## Project Structure

```
src/main/java/com/example/fileprocessor/
├── FileProcessorApplication.java      # Main application class
├── config/                            # Configuration classes
│   └── AsyncConfig.java              # Async executor configuration
├── controller/                        # REST controllers
│   ├── FileProcessingController.java # File upload and status APIs
│   └── HealthController.java         # Health check endpoint
├── dto/                              # Data Transfer Objects
│   ├── FileProcessingStatusDTO.java # Status DTO
│   └── FileUploadResponse.java      # Upload response DTO
├── entity/                           # JPA entities
│   ├── FileProcessingRecord.java    # Processing record entity
│   └── ProcessedRecord.java         # Processed record entity
├── model/                            # Enums and models
│   ├── ProcessingStatus.java         # Processing status enum
│   └── FileType.java                # File type enum
├── repository/                       # Data access layer
│   ├── FileProcessingRecordRepository.java
│   └── ProcessedRecordRepository.java
├── service/                          # Business logic
│   ├── FileProcessingService.java   # Main processing service
│   ├── FileStorageService.java      # File storage service
│   ├── CsvParserService.java        # CSV parsing and validation
│   └── JsonParserService.java       # JSON parsing and validation
└── exception/                        # Exception handling
    └── GlobalExceptionHandler.java  # Global exception handler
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
# File Upload Configuration
spring.servlet.multipart.max-file-size=10MB
spring.servlet.multipart.max-request-size=10MB
file.upload.directory=uploads
file.processing.async=true

# CSV Processing Configuration
csv.validation.max-rows=10000
csv.validation.allow-empty-rows=false

# JSON Processing Configuration
json.validation.max-array-size=10000
```

## API Endpoints

### File Upload

```http
POST /api/files/upload
Content-Type: multipart/form-data

file: [CSV or JSON file]
```

**Response** (202 Accepted):
```json
{
  "processingId": 1,
  "message": "File uploaded and processing started",
  "fileName": "data.csv"
}
```

### Get Processing Status

```http
GET /api/files/status/{id}
```

**Response** (200 OK):
```json
{
  "id": 1,
  "fileName": "abc123.csv",
  "originalFileName": "data.csv",
  "fileType": "CSV",
  "status": "COMPLETED",
  "uploadTime": "2024-01-01T10:00:00",
  "processingStartTime": "2024-01-01T10:00:01",
  "processingEndTime": "2024-01-01T10:00:05",
  "totalRecords": 100,
  "processedRecords": 95,
  "failedRecords": 5,
  "processingResult": "CSV Processing Summary:\nTotal Rows: 100\nProcessed: 95\nFailed: 5"
}
```

### Get All Processing Records

```http
GET /api/files/status
```

### Get Processing Records by Status

```http
GET /api/files/status/status/{status}
```

Status values: `PENDING`, `PROCESSING`, `COMPLETED`, `FAILED`

### Health Check

```http
GET /health
```

## Usage Examples

### Upload CSV File

```bash
curl -X POST http://localhost:8080/api/files/upload \
  -F "file=@data.csv"
```

### Upload JSON File

```bash
curl -X POST http://localhost:8080/api/files/upload \
  -F "file=@data.json"
```

### Check Processing Status

```bash
curl http://localhost:8080/api/files/status/1
```

### Get All Completed Files

```bash
curl http://localhost:8080/api/files/status/status/COMPLETED
```

## File Format Requirements

### CSV Format

- First row must contain headers
- All rows must have the same number of columns as headers
- Empty rows are rejected by default (configurable)

Example:
```csv
name,email,age
John Doe,john@example.com,30
Jane Smith,jane@example.com,25
```

### JSON Format

- Must be an object or array of objects
- Objects should have consistent structure

Example (Array):
```json
[
  {"name": "John Doe", "email": "john@example.com", "age": 30},
  {"name": "Jane Smith", "email": "jane@example.com", "age": 25}
]
```

Example (Single Object):
```json
{
  "name": "John Doe",
  "email": "john@example.com",
  "age": 30
}
```

## Processing Status Flow

1. **PENDING**: File uploaded, waiting to be processed
2. **PROCESSING**: File is currently being processed
3. **COMPLETED**: Processing finished successfully
4. **FAILED**: Processing encountered an error

## Error Handling

The service handles various errors:

- **File Size Exceeded**: Returns 413 Payload Too Large
- **Invalid File Type**: Returns 400 Bad Request
- **Parsing Errors**: Stored in processing record with details
- **Validation Errors**: Recorded per row/item with specific error messages

Error response format:
```json
{
  "timestamp": "2024-01-01T10:00:00",
  "status": 400,
  "error": "Bad Request",
  "message": "Unsupported file type. Only CSV and JSON files are supported"
}
```

## Validation Features

### CSV Validation

- Header validation
- Row count validation
- Column count validation
- Empty row detection
- Required header checking (configurable)

### JSON Validation

- Structure validation
- Required field checking (configurable)
- Array size limits
- Type validation

## Database

The application uses H2 in-memory database by default. Processing records are persisted and can be viewed via:

- H2 Console: `http://localhost:8080/h2-console`
  - JDBC URL: `jdbc:h2:mem:filedb`
  - Username: `sa`
  - Password: (empty)

### Database Schema

- **file_processing_records**: Stores file upload and processing information
- **processed_records**: Stores individual records with validation results

## Logging

Logs are written to:
- **Console**: All log levels
- **File**: `logs/file-processor.log` (if configured)

Example log entry:
```
2024-01-01 10:00:00 - File processing completed: abc123.csv - Processed: 95, Failed: 5
```

## Production Considerations

1. **Database**: Replace H2 with PostgreSQL or MySQL for production
2. **File Storage**: Use cloud storage (S3, Azure Blob) for file persistence
3. **File Cleanup**: Implement cleanup job for old files
4. **Monitoring**: Add metrics and monitoring (Prometheus, Grafana)
5. **Rate Limiting**: Add rate limiting for file uploads
6. **Authentication**: Add authentication and authorization
7. **File Size Limits**: Configure appropriate file size limits
8. **Error Notifications**: Add email/Slack notifications for processing failures
9. **Retry Mechanism**: Implement retry for failed processing
10. **Streaming**: For very large files, consider streaming processing

## License

MIT
