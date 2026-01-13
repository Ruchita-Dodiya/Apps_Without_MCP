# File Upload Service

A secure, production-ready Node.js service for handling file uploads with comprehensive validation, size limits, type checking, error handling, and structured logging.

## Features

- **Secure File Upload**: Multiple file upload support with validation
- **Size Limits**: Configurable maximum file size
- **Type Validation**: MIME type and file extension validation
- **Content Detection**: Actual file type detection from file content
- **Error Handling**: Comprehensive error handling with detailed messages
- **Structured Logging**: File and console logging with different log levels
- **File Management**: Upload, list, download, and delete files
- **Metadata Tracking**: Store file metadata in MongoDB
- **Duplicate Detection**: SHA-256 hash-based duplicate file detection
- **Modular Architecture**: Clean separation of concerns

## Project Structure

```
.
├── src/
│   ├── config/                 # Configuration files
│   │   ├── config.js          # Application configuration
│   │   └── database.js         # Database connection
│   ├── controllers/            # Request handlers
│   │   └── fileController.js  # File upload/download controllers
│   ├── middleware/             # Custom middleware
│   │   ├── upload.js          # Multer upload configuration
│   │   ├── validation.js      # Request validation
│   │   ├── validators.js      # Validation rules
│   │   └── errorHandler.js   # Error handling middleware
│   ├── models/                # Database models
│   │   └── File.js            # File metadata model
│   ├── routes/                # Route definitions
│   │   └── fileRoutes.js      # File routes
│   ├── services/              # Business logic layer
│   │   └── fileService.js    # File management service
│   ├── utils/                 # Utility functions
│   │   ├── fileValidator.js  # File validation utilities
│   │   ├── fileStorage.js    # File storage utilities
│   │   └── logger.js         # Logging utility
│   └── server.js              # Application entry point
├── uploads/                   # Uploaded files directory
├── logs/                      # Log files
├── package.json
├── .env.example
└── README.md
```

## Prerequisites

- Node.js (>= 16.0.0)
- MongoDB (local or cloud instance like MongoDB Atlas)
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
   MONGODB_URI=mongodb://localhost:27017/fileuploads
   UPLOAD_DIR=./uploads
   MAX_FILE_SIZE=10485760
   MAX_FILES=5
   ALLOWED_MIME_TYPES=image/jpeg,image/png,image/gif,application/pdf,text/plain
   ALLOWED_EXTENSIONS=.jpg,.jpeg,.png,.gif,.pdf,.txt
   GENERATE_UNIQUE_NAMES=true
   PRESERVE_ORIGINAL_NAME=false
   CORS_ORIGINS=http://localhost:3000,http://localhost:3001
   RATE_LIMIT_WINDOW_MS=900000
   RATE_LIMIT_MAX=50
   LOG_LEVEL=info
   LOG_FILE=logs/app.log
   ```

3. **Start MongoDB** (if running locally):
   ```bash
   mongod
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

### File Upload

- `POST /api/files/upload` - Upload one or more files

### File Management

- `GET /api/files` - Get all files with pagination and filtering
- `GET /api/files/:id` - Get file metadata by ID
- `GET /api/files/:id/download` - Download file by ID
- `GET /api/files/:id/stats` - Get file statistics
- `DELETE /api/files/:id` - Delete file

## Usage Examples

### 1. Upload Files

Using curl:
```bash
curl -X POST http://localhost:3000/api/files/upload \
  -F "files=@/path/to/file1.jpg" \
  -F "files=@/path/to/file2.pdf" \
  -F "uploadedBy=user123"
```

Using JavaScript (FormData):
```javascript
const formData = new FormData();
formData.append('files', fileInput.files[0]);
formData.append('files', fileInput.files[1]);
formData.append('uploadedBy', 'user123');

fetch('http://localhost:3000/api/files/upload', {
  method: 'POST',
  body: formData
})
.then(response => response.json())
.then(data => console.log(data));
```

Response:
```json
{
  "success": true,
  "message": "2 file(s) uploaded successfully",
  "data": {
    "files": [
      {
        "_id": "...",
        "originalName": "file1.jpg",
        "storedName": "abc123def456.jpg",
        "mimeType": "image/jpeg",
        "size": 123456,
        "extension": ".jpg",
        "hash": "sha256hash...",
        "uploadedBy": "user123",
        "createdAt": "2024-01-01T12:00:00.000Z"
      }
    ]
  }
}
```

### 2. List Files

```bash
curl -X GET "http://localhost:3000/api/files?page=1&limit=10&mimeType=image/jpeg"
```

### 3. Download File

```bash
curl -X GET http://localhost:3000/api/files/FILE_ID/download --output downloaded_file.jpg
```

### 4. Get File Metadata

```bash
curl -X GET http://localhost:3000/api/files/FILE_ID
```

### 5. Delete File

```bash
curl -X DELETE http://localhost:3000/api/files/FILE_ID
```

## File Validation

The service performs comprehensive validation:

1. **File Size**: Must be within `MAX_FILE_SIZE` limit
2. **File Extension**: Must match one of the allowed extensions
3. **MIME Type**: Validated from request header
4. **Content Detection**: Actual file type detected from file content using `file-type`
5. **Filename Sanitization**: Dangerous characters removed, path traversal prevented

### Validation Errors

The API returns detailed validation errors:

```json
{
  "success": false,
  "message": "File validation failed",
  "errors": [
    "File size exceeds maximum allowed size of 10MB",
    "MIME type 'application/x-executable' is not allowed"
  ],
  "details": [
    {
      "originalName": "file.exe",
      "isValid": false,
      "errors": [...],
      "warnings": [...]
    }
  ]
}
```

## Configuration

### File Upload Settings

- `MAX_FILE_SIZE`: Maximum file size in bytes (default: 10MB)
- `MAX_FILES`: Maximum number of files per request (default: 5)
- `ALLOWED_MIME_TYPES`: Comma-separated list of allowed MIME types
- `ALLOWED_EXTENSIONS`: Comma-separated list of allowed file extensions
- `GENERATE_UNIQUE_NAMES`: Generate unique filenames (default: true)
- `PRESERVE_ORIGINAL_NAME`: Include original name in generated filename (default: false)

### Security Settings

- `UPLOAD_DIR`: Directory for storing uploaded files
- `RATE_LIMIT_MAX`: Maximum requests per window (default: 50)
- `RATE_LIMIT_WINDOW_MS`: Rate limit window in milliseconds (default: 15 minutes)

## Error Handling

The service includes comprehensive error handling:

- **Validation errors**: Returns 400 with detailed validation messages
- **File not found**: Returns 404
- **File too large**: Returns 400 with size limit information
- **Unsupported file type**: Returns 400 with allowed types
- **Storage errors**: Returns 500 with error details
- **General errors**: Returns 500 with generic message (detailed error logged)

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
[2024-01-01T12:00:00.000Z] [INFO] File uploaded successfully: file.jpg -> abc123.jpg (507f1f77bcf86cd799439011)
[2024-01-01T12:00:01.000Z] [WARN] File validation warning for 'file.jpg': MIME type mismatch
[2024-01-01T12:00:02.000Z] [ERROR] Error saving file: EACCES: permission denied
```

## Database

The application uses MongoDB to store file metadata:

### File Model Fields
- `originalName`: Original filename
- `storedName`: Unique stored filename
- `filePath`: Full path to file on disk
- `mimeType`: MIME type from request
- `detectedMimeType`: MIME type detected from content
- `size`: File size in bytes
- `extension`: File extension
- `hash`: SHA-256 hash of file content
- `uploadedBy`: User identifier
- `ipAddress`: Uploader IP address
- `isActive`: Active status
- `timestamps`: createdAt, updatedAt

## Security Features

1. **File Type Validation**: Both extension and MIME type validation
2. **Content Detection**: Actual file type detection prevents spoofing
3. **Filename Sanitization**: Prevents path traversal attacks
4. **Size Limits**: Prevents DoS attacks
5. **Rate Limiting**: Prevents abuse
6. **Helmet**: Security headers
7. **CORS**: Configurable cross-origin resource sharing

## Production Considerations

1. **Use a proper database**: Replace MongoDB with managed service
2. **File Storage**: Consider cloud storage (S3, Azure Blob, etc.)
3. **Virus Scanning**: Implement virus scanning (ClamAV, etc.)
4. **CDN**: Use CDN for file delivery
5. **Monitoring**: Set up application monitoring
6. **Backup**: Regular backups of uploaded files
7. **Access Control**: Implement authentication/authorization
8. **HTTPS**: Use HTTPS in production

## License

MIT
