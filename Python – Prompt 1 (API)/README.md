# Python REST API

A production-ready REST API built with FastAPI, featuring authentication, CRUD operations, request validation, error handling, logging, and configuration management.

## Features

- **Authentication**: JWT-based authentication with password hashing
- **CRUD Operations**: Full Create, Read, Update, Delete operations for items
- **Request Validation**: Pydantic schemas for request/response validation
- **Error Handling**: Comprehensive error handling with custom exception handlers
- **Logging**: Structured logging with file and console handlers
- **Configuration Management**: Environment-based configuration using Pydantic Settings
- **Modular Architecture**: Organized into routes, services, models, and utils modules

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
│   │   ├── user.py             # User model
│   │   └── item.py            # Item model
│   ├── schemas/                # Pydantic schemas for validation
│   │   ├── __init__.py
│   │   ├── user.py            # User schemas
│   │   └── item.py            # Item schemas
│   ├── services/               # Business logic layer
│   │   ├── __init__.py
│   │   ├── auth_service.py    # Authentication service
│   │   └── item_service.py    # Item CRUD service
│   ├── routes/                 # API routes
│   │   ├── __init__.py
│   │   ├── auth.py            # Authentication routes
│   │   └── items.py           # Item CRUD routes
│   └── utils/                  # Utility modules
│       ├── __init__.py
│       ├── logger.py          # Logging utility
│       └── security.py        # Security utilities (JWT, password hashing)
├── requirements.txt
└── README.md
```

## Installation

1. **Clone the repository** (or navigate to the project directory)

2. **Create a virtual environment**:
   ```bash
   python -m venv venv
   ```

3. **Activate the virtual environment**:
   - On Windows:
     ```bash
     venv\Scripts\activate
     ```
   - On Linux/Mac:
     ```bash
     source venv/bin/activate
     ```

4. **Install dependencies**:
   ```bash
   pip install -r requirements.txt
   ```

## Configuration

Create a `.env` file in the root directory to customize settings:

```env
# Application
APP_NAME=REST API
APP_VERSION=1.0.0
DEBUG=False

# Database
DATABASE_URL=sqlite:///./app.db

# Security
SECRET_KEY=your-secret-key-change-this-in-production
ALGORITHM=HS256
ACCESS_TOKEN_EXPIRE_MINUTES=30

# CORS
CORS_ORIGINS=["*"]

# Logging
LOG_LEVEL=INFO
LOG_FILE=app.log
```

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

### Authentication

- `POST /auth/register` - Register a new user
- `POST /auth/login` - Login and get access token
- `GET /auth/me` - Get current user information

### Items (CRUD)

- `POST /items` - Create a new item (requires authentication)
- `GET /items` - Get all items for current user (requires authentication)
- `GET /items/{item_id}` - Get a specific item (requires authentication)
- `PUT /items/{item_id}` - Update an item (requires authentication)
- `DELETE /items/{item_id}` - Delete an item (requires authentication)

## Usage Examples

### 1. Register a new user

```bash
curl -X POST "http://localhost:8000/auth/register" \
  -H "Content-Type: application/json" \
  -d '{
    "username": "john_doe",
    "email": "john@example.com",
    "password": "securepassword123"
  }'
```

### 2. Login

```bash
curl -X POST "http://localhost:8000/auth/login" \
  -H "Content-Type: application/x-www-form-urlencoded" \
  -d "username=john_doe&password=securepassword123"
```

Response:
```json
{
  "access_token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...",
  "token_type": "bearer"
}
```

### 3. Create an item

```bash
curl -X POST "http://localhost:8000/items" \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN" \
  -H "Content-Type: application/json" \
  -d '{
    "title": "My First Item",
    "description": "This is a description"
  }'
```

### 4. Get all items

```bash
curl -X GET "http://localhost:8000/items" \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN"
```

### 5. Update an item

```bash
curl -X PUT "http://localhost:8000/items/1" \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN" \
  -H "Content-Type: application/json" \
  -d '{
    "title": "Updated Title",
    "description": "Updated description"
  }'
```

### 6. Delete an item

```bash
curl -X DELETE "http://localhost:8000/items/1" \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN"
```

## Authentication

All item endpoints require authentication. Include the JWT token in the Authorization header:

```
Authorization: Bearer YOUR_ACCESS_TOKEN
```

Tokens expire after 30 minutes (configurable via `ACCESS_TOKEN_EXPIRE_MINUTES`).

## Database

The application uses SQLite by default (configured in `config.py`). The database file (`app.db`) will be created automatically on first run.

To use a different database (e.g., PostgreSQL), update the `DATABASE_URL` in your `.env` file:

```env
DATABASE_URL=postgresql://user:password@localhost/dbname
```

## Logging

Logs are written to:
- Console (INFO level and above)
- File: `app.log` (DEBUG level and above, if configured)

Log format includes timestamp, logger name, level, function name, line number, and message.

## Error Handling

The API includes comprehensive error handling:
- **Validation errors**: Returns 422 with detailed validation messages
- **HTTP errors**: Returns appropriate status codes with error details
- **General errors**: Returns 500 with generic error message (detailed error logged)

## Security Features

- Password hashing using bcrypt
- JWT token-based authentication
- Token expiration
- User activation status checking
- Ownership verification for item operations

## Development

### Code Organization

- **Models**: SQLAlchemy database models
- **Schemas**: Pydantic models for request/response validation
- **Services**: Business logic and data access
- **Routes**: API endpoints and request handling
- **Utils**: Reusable utilities (logging, security)

### Adding New Features

1. Create model in `app/models/`
2. Create schemas in `app/schemas/`
3. Implement service logic in `app/services/`
4. Create routes in `app/routes/`
5. Register routes in `app/main.py`

## License

This project is open source and available for use.
