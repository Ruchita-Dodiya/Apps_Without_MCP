# Python Authentication System with JWT and RBAC

A production-ready authentication system built with FastAPI, featuring JWT-based authentication, role-based access control (RBAC), password hashing, token validation, middleware, and comprehensive configuration management.

## Features

- **JWT-Based Authentication**: Secure token-based authentication with access and refresh tokens
- **Role-Based Access Control (RBAC)**: Fine-grained permission system with roles and permissions
- **Password Security**: 
  - Bcrypt password hashing
  - Configurable password strength requirements
  - Password validation on registration
- **Token Management**:
  - Access tokens (short-lived, default 30 minutes)
  - Refresh tokens (long-lived, default 7 days)
  - Token validation and refresh endpoint
- **Middleware**:
  - Authentication middleware for route protection
  - RBAC middleware with role and permission checking
- **Configuration Management**: Environment-based configuration with Pydantic Settings
- **Structured Logging**: Comprehensive logging with file rotation
- **Error Handling**: Custom exception handlers for all error types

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
│   │   └── role.py             # Role and Permission models
│   ├── schemas/                # Pydantic schemas for validation
│   │   ├── __init__.py
│   │   ├── user.py             # User schemas
│   │   └── role.py             # Role and Permission schemas
│   ├── services/               # Business logic layer
│   │   ├── __init__.py
│   │   ├── auth_service.py    # Authentication service
│   │   └── rbac_service.py    # RBAC service
│   ├── routes/                 # API routes
│   │   ├── __init__.py
│   │   ├── auth.py             # Authentication routes
│   │   └── rbac.py            # RBAC routes
│   ├── middleware/             # Middleware
│   │   ├── __init__.py
│   │   ├── auth_middleware.py  # Authentication middleware
│   │   └── rbac_middleware.py # RBAC middleware
│   └── utils/                  # Utility modules
│       ├── __init__.py
│       ├── logger.py          # Structured logging utility
│       └── security.py        # Security utilities (JWT, password hashing)
├── requirements.txt
└── README.md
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

Create a `.env` file in the root directory to customize settings:

```env
# Application
APP_NAME=Authentication Service
APP_VERSION=1.0.0
DEBUG=False

# Database
DATABASE_URL=sqlite:///./app.db

# JWT Configuration
SECRET_KEY=your-secret-key-change-this-in-production-use-a-strong-random-key
ALGORITHM=HS256
ACCESS_TOKEN_EXPIRE_MINUTES=30
REFRESH_TOKEN_EXPIRE_DAYS=7

# Password Policy
PASSWORD_MIN_LENGTH=8
PASSWORD_REQUIRE_UPPERCASE=True
PASSWORD_REQUIRE_LOWERCASE=True
PASSWORD_REQUIRE_NUMBERS=True
PASSWORD_REQUIRE_SPECIAL=True

# CORS
CORS_ORIGINS=["*"]

# Logging
LOG_LEVEL=INFO
LOG_FILE=app.log
```

### Configuration Options

- **SECRET_KEY**: Secret key for JWT token signing (MUST be changed in production)
- **ACCESS_TOKEN_EXPIRE_MINUTES**: Access token expiration time in minutes
- **REFRESH_TOKEN_EXPIRE_DAYS**: Refresh token expiration time in days
- **PASSWORD_***: Password strength requirements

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
- `POST /auth/login` - Login and get access/refresh tokens
- `POST /auth/refresh` - Refresh access token
- `GET /auth/me` - Get current user information

### RBAC (Role-Based Access Control)

- `POST /rbac/roles` - Create a new role (requires `roles:create` permission)
- `GET /rbac/roles` - List all roles (requires `roles:read` permission)
- `POST /rbac/permissions` - Create a new permission (requires `permissions:create` permission)
- `GET /rbac/permissions` - List all permissions (requires `permissions:read` permission)
- `POST /rbac/users/{user_id}/roles` - Assign roles to a user (requires `users:update` permission)
- `GET /rbac/users/{user_id}/permissions` - Get user permissions (requires `users:read` permission)

## Usage Examples

### 1. Register a New User

```bash
curl -X POST "http://localhost:8000/auth/register" \
  -H "Content-Type: application/json" \
  -d '{
    "username": "john_doe",
    "email": "john@example.com",
    "password": "SecurePass123!",
    "full_name": "John Doe"
  }'
```

Response:
```json
{
  "id": 1,
  "username": "john_doe",
  "email": "john@example.com",
  "full_name": "John Doe",
  "is_active": true,
  "is_verified": false,
  "created_at": "2024-01-01T12:00:00",
  "roles": []
}
```

### 2. Login

```bash
curl -X POST "http://localhost:8000/auth/login" \
  -H "Content-Type: application/x-www-form-urlencoded" \
  -d "username=john_doe&password=SecurePass123!"
```

Response:
```json
{
  "access_token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...",
  "refresh_token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...",
  "token_type": "bearer"
}
```

### 3. Get Current User Info

```bash
curl -X GET "http://localhost:8000/auth/me" \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN"
```

### 4. Refresh Access Token

```bash
curl -X POST "http://localhost:8000/auth/refresh" \
  -H "Content-Type: application/json" \
  -d '{
    "refresh_token": "YOUR_REFRESH_TOKEN"
  }'
```

### 5. Create a Role

```bash
curl -X POST "http://localhost:8000/rbac/roles" \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN" \
  -H "Content-Type: application/json" \
  -d '{
    "name": "editor",
    "description": "Content editor role",
    "permission_ids": [1, 2, 3]
  }'
```

### 6. Assign Roles to User

```bash
curl -X POST "http://localhost:8000/rbac/users/1/roles" \
  -H "Authorization: Bearer YOUR_ACCESS_TOKEN" \
  -H "Content-Type: application/json" \
  -d '{
    "role_ids": [1, 2]
  }'
```

## Authentication Flow

1. **Registration**: User registers with username, email, and password
2. **Login**: User logs in and receives access token and refresh token
3. **API Requests**: Include access token in Authorization header: `Bearer <token>`
4. **Token Refresh**: When access token expires, use refresh token to get a new access token

## RBAC System

### Roles and Permissions

- **Roles**: Groups of permissions (e.g., "admin", "user", "editor")
- **Permissions**: Fine-grained access control (e.g., "users:create", "posts:read")
- **Format**: Permissions follow `resource:action` format

### Default Roles

On first startup, the system creates:
- **admin**: Full access to all resources
- **user**: Read-only access

### Using RBAC in Your Routes

```python
from app.middleware.rbac_middleware import require_role, require_permission

# Require a specific role
@router.get("/admin-only")
async def admin_endpoint(
    current_user: User = Depends(require_role("admin"))
):
    return {"message": "Admin only"}

# Require a specific permission
@router.post("/create-post")
async def create_post(
    current_user: User = Depends(require_permission("posts", "create"))
):
    return {"message": "Post created"}

# Require any of multiple roles
from app.middleware.rbac_middleware import require_any_role

@router.get("/moderator-or-admin")
async def moderator_endpoint(
    current_user: User = Depends(require_any_role(["admin", "moderator"]))
):
    return {"message": "Moderator or admin"}
```

## Password Policy

The system enforces configurable password requirements:
- Minimum length (default: 8 characters)
- Uppercase letters (optional)
- Lowercase letters (optional)
- Numbers (optional)
- Special characters (optional)

Configure in `.env` file or `config.py`.

## Security Features

1. **Password Hashing**: Bcrypt with automatic salt generation
2. **JWT Tokens**: Signed tokens with expiration
3. **Token Validation**: Comprehensive token verification
4. **Role-Based Access**: Fine-grained permission system
5. **Input Validation**: Pydantic schemas for all inputs
6. **SQL Injection Protection**: SQLAlchemy ORM prevents SQL injection

## Logging

Structured logs are written to:
- **Console**: INFO level and above
- **File**: `app.log` (DEBUG level and above, if configured) with rotation

Log format:
```
YYYY-MM-DD HH:MM:SS | LEVEL     | logger | function:line | message
```

## Database

The application uses SQLite by default. The database file (`app.db`) will be created automatically on first run.

Tables:
- `users`: User accounts
- `roles`: Role definitions
- `permissions`: Permission definitions
- `user_roles`: User-role associations
- `role_permissions`: Role-permission associations

To use PostgreSQL or MySQL, update `DATABASE_URL` in your `.env` file:
```env
DATABASE_URL=postgresql://user:password@localhost/dbname
```

## Error Handling

The API includes comprehensive error handling:
- **Validation errors**: Returns 422 with detailed validation messages
- **Authentication errors**: Returns 401 with appropriate messages
- **Authorization errors**: Returns 403 for insufficient permissions
- **General errors**: Returns 500 with generic message (detailed error logged)

## Development

### Adding New Endpoints with RBAC

```python
from fastapi import APIRouter, Depends
from app.models.user import User
from app.middleware.rbac_middleware import require_permission

router = APIRouter()

@router.get("/protected")
async def protected_endpoint(
    current_user: User = Depends(require_permission("resource", "action"))
):
    return {"message": "Protected endpoint"}
```

### Creating Custom Permissions

Use the API or directly in code:
```python
from app.services.rbac_service import RBACService

permission = RBACService.create_permission(
    db,
    name="custom:action",
    resource="custom",
    action="action",
    description="Custom permission"
)
```

## License

This project is open source and available for use.
