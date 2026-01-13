# Python File Upload/Download Service

A secure, production-ready file upload and download service built with FastAPI, featuring comprehensive validation, security measures, error handling, and structured logging.

## Features

- **Secure File Upload**: Validated file uploads with size limits and MIME type checking
- **Secure File Download**: Safe file retrieval with path validation
- **File Validation**: 
  - File size limits (configurable)
  - MIME type validation (using python-magic)
  - File extension checking
  - Filename sanitization
- **Error Handling**: Comprehensive error handling with custom exception handlers
- **Structured Logging**: Detailed logging with file rotation and console output
- **Configuration Management**: Environment-based configuration using Pydantic Settings
- **Modular Architecture**: Organized into routes, services, models, and utils modules
- **File Metadata Tracking**: Database-backed file metadata with SHA-256 hashing
- **Security Features**: 
  - Secure filename generation
  - Path traversal prevention
  - File hash calculation for integrity verification

## Project Structure

```
.
├── app/
│   ├── __init__.py
│   ├── main.py                 # FastAPI application entry point
│   ├── config.py               # Configuration management
│   ├── exceptions.py           # Custom exception handlers
│   ├── models/                 # Database models
│   │   ├── __init__.py
│   │   ├── database.py         # Database configuration
│   │   └── file.py             # File metadata model
│   ├── schemas/                # Pydantic schemas for validation
│   │   ├── __init__.py
│   │   └── file.py             # File schemas
│   ├── services/               # Business logic layer
│   │   ├── __init__.py
│   │   └── file_service.py     # File upload/download service
│   ├── routes/                 # API routes
│   │   ├── __init__.py
│   │   └── files.py            # File upload/download routes
│   └── utils/                  # Utility modules
│       ├── __init__.py
│       ├── logger.py           # Structured logging utility
│       ├── validation.py       # File validation utilities
│       └── security.py         # Security utilities
├── requirements.txt
└── README.md
```

## Installation

### Prerequisites

- Python 3.8+
- For MIME type detection, you may need to install `libmagic`:
  - **Windows**: Download from [GitHub](https://github.com/pidydx/libmagicwin64) or use `pip install python-magic-bin`
  - **Linux**: `sudo apt-get install libmagic1` (Debian/Ubuntu) or `sudo yum install file-devel` (RHEL/CentOS)
  - **macOS**: `brew install libmagic`

### Setup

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

4. **For Windows users** (if python-magic doesn't work):
   ```bash
   pip install python-magic-bin
   ```

## Configuration

Create a `.env` file in the root directory to customize settings:

```env
# Application
APP_NAME=File Upload/Download Service
APP_VERSION=1.0.0
DEBUG=False

# Database
DATABASE_URL=sqlite:///./app.db

# File Storage
UPLOAD_DIR=./uploads
MAX_FILE_SIZE=10485760
ALLOWED_MIME_TYPES=["image/jpeg","image/png","image/gif","application/pdf","text/plain","application/json","text/csv"]
ALLOWED_EXTENSIONS=[".jpg",".jpeg",".png",".gif",".pdf",".txt",".json",".csv"]

# Security
SECRET_KEY=your-secret-key-change-this-in-production
ENABLE_AUTH=False

# CORS
CORS_ORIGINS=["*"]

# Logging
LOG_LEVEL=INFO
LOG_FILE=app.log
```

### Configuration Options

- **UPLOAD_DIR**: Directory where uploaded files are stored (default: `./uploads`)
- **MAX_FILE_SIZE**: Maximum file size in bytes (default: 10MB)
- **ALLOWED_MIME_TYPES**: Comma-separated list or JSON array of allowed MIME types
- **ALLOWED_EXTENSIONS**: Comma-separated list or JSON array of allowed file extensions
- **LOG_LEVEL**: Logging level (DEBUG, INFO, WARNING, ERROR, CRITICAL)

## Running the Application

Start the development server:

```bash
uvicorn app.main:app --reload
```

The API will be available at:
- API: http://localhost:8000
- Interactive API docs: http://localhost:8000/docs
- Alternative docs: http://localhost:8000/redoc

## API Endpoints

### File Upload

- `POST /files/upload` - Upload a file (with validation)

### File Download

- `GET /files/{file_id}` - Download a file by ID
- `GET /files/{file_id}/metadata` - Get file metadata

### File Management

- `GET /files` - List all files (with pagination)
- `DELETE /files/{file_id}` - Delete a file

### Utility

- `GET /` - API information
- `GET /health` - Health check endpoint

## Usage Examples

### 1. Upload a File

```bash
curl -X POST "http://localhost:8000/files/upload" \
  -F "file=@/path/to/your/file.jpg" \
  -F "uploader_id=1"
```

Response:
```json
{
  "id": 1,
  "original_filename": "file.jpg",
  "stored_filename": "1_abc123def456.jpg",
  "mime_type": "image/jpeg",
  "file_size": 123456,
  "file_hash": "sha256hash...",
  "uploader_id": 1,
  "created_at": "2024-01-01T12:00:00",
  "message": "File uploaded successfully"
}
```

### 2. Download a File

```bash
curl -X GET "http://localhost:8000/files/1" \
  --output downloaded_file.jpg
```

### 3. Get File Metadata

```bash
curl -X GET "http://localhost:8000/files/1/metadata"
```

Response:
```json
{
  "id": 1,
  "original_filename": "file.jpg",
  "stored_filename": "1_abc123def456.jpg",
  "mime_type": "image/jpeg",
  "file_size": 123456,
  "file_hash": "sha256hash...",
  "uploader_id": 1,
  "created_at": "2024-01-01T12:00:00",
  "updated_at": null
}
```

### 4. List Files

```bash
curl -X GET "http://localhost:8000/files?skip=0&limit=10&uploader_id=1"
```

Response:
```json
{
  "files": [...],
  "total": 50,
  "page": 1,
  "page_size": 10
}
```

### 5. Delete a File

```bash
curl -X DELETE "http://localhost:8000/files/1"
```

Response:
```json
{
  "message": "File deleted successfully",
  "deleted_file_id": 1
}
```

## File Validation

The service performs comprehensive validation on uploaded files:

1. **File Size**: Must be within `MAX_FILE_SIZE` limit
2. **MIME Type**: Detected using `python-magic` and validated against allowed types
3. **File Extension**: Must match one of the allowed extensions
4. **Filename**: Sanitized to prevent path traversal attacks

### Validation Errors

- **413 Request Entity Too Large**: File exceeds size limit
- **415 Unsupported Media Type**: MIME type or extension not allowed
- **400 Bad Request**: Invalid filename or other validation failure

## Security Features

1. **Secure Filename Generation**: Random tokens prevent filename collisions and guessing
2. **Path Traversal Prevention**: All file paths are validated to prevent directory traversal
3. **File Hashing**: SHA-256 hashes calculated for integrity verification
4. **Input Sanitization**: Filenames are sanitized to remove dangerous characters

## Logging

Structured logs are written to:
- **Console**: INFO level and above with structured format
- **File**: `app.log` (DEBUG level and above, if configured) with rotation

Log format:
```
YYYY-MM-DD HH:MM:SS | LEVEL     | logger | function:line | message
```

Example log entries:
```
2024-01-01 12:00:00 | INFO      | app.services.file_service | upload_file:45 | File uploaded successfully: file.jpg -> 1_abc123.jpg (ID: 1, Size: 123456 bytes)
2024-01-01 12:00:01 | WARNING   | app.utils.validation | validate_mime_type:67 | MIME type validation failed: file.exe (detected: application/x-msdownload)
```

## Error Handling

The API includes comprehensive error handling:

- **Validation errors**: Returns 422 with detailed validation messages
- **File not found**: Returns 404 with appropriate message
- **File too large**: Returns 413 with size limit information
- **Unsupported media type**: Returns 415 with allowed types/extensions
- **General errors**: Returns 500 with generic error message (detailed error logged)

## Database

The application uses SQLite by default (configured in `config.py`). The database file (`app.db`) will be created automatically on first run.

The `file_metadata` table stores:
- Original and stored filenames
- File path, size, and MIME type
- SHA-256 hash for integrity
- Upload timestamp and optional uploader ID

To use a different database (e.g., PostgreSQL), update the `DATABASE_URL` in your `.env` file:

```env
DATABASE_URL=postgresql://user:password@localhost/dbname
```

## Development

### Code Organization

- **Models**: SQLAlchemy database models for file metadata
- **Schemas**: Pydantic models for request/response validation
- **Services**: Business logic for file operations (upload, download, delete)
- **Routes**: API endpoints and request handling
- **Utils**: Reusable utilities (logging, validation, security)

### Adding New Features

1. Create/update models in `app/models/`
2. Create schemas in `app/schemas/`
3. Implement service logic in `app/services/`
4. Create routes in `app/routes/`
5. Register routes in `app/main.py`

## Troubleshooting

### python-magic Installation Issues

If you encounter issues with `python-magic`:

**Windows**: 
```bash
pip install python-magic-bin
```

**Linux**: Install system library first:
```bash
sudo apt-get install libmagic1  # Debian/Ubuntu
sudo yum install file-devel     # RHEL/CentOS
```

**macOS**:
```bash
brew install libmagic
```

### File Upload Fails

- Check file size is within limits
- Verify MIME type and extension are allowed
- Check upload directory permissions
- Review logs for detailed error messages

### File Download Fails

- Verify file exists in database
- Check file exists on disk
- Review logs for path validation errors

## License

This project is open source and available for use.
