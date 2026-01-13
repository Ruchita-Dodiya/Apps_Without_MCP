# PHP REST API - User and Role Management

A production-ready PHP REST API for managing users and roles with role-based access control (RBAC), input validation, and comprehensive error handling.

## Features

- **User Management**: CRUD operations for users
- **Role Management**: CRUD operations for roles with permissions
- **Authentication**: JWT-based authentication
- **Role-Based Access Control (RBAC)**: Middleware for role-based authorization
- **Input Validation**: Comprehensive validation middleware
- **Error Handling**: Centralized error handling with proper HTTP status codes
- **Modular Structure**: Clean, organized folder structure following PSR-4 standards
- **Database**: MySQL database with proper relationships

## Project Structure

```
.
├── src/
│   ├── Core/                    # Core framework classes
│   │   ├── Config.php          # Configuration management
│   │   ├── Database.php        # Database connection
│   │   ├── Router.php          # Routing system
│   │   ├── Response.php       # Response formatting
│   │   ├── JWT.php             # JWT token handling
│   │   └── ErrorHandler.php    # Error handling
│   ├── Controllers/            # Request handlers
│   │   ├── AuthController.php  # Authentication endpoints
│   │   ├── UserController.php  # User management endpoints
│   │   └── RoleController.php  # Role management endpoints
│   ├── Models/                 # Data models
│   │   ├── User.php            # User model
│   │   └── Role.php            # Role model
│   └── Middleware/             # Middleware classes
│       ├── AuthMiddleware.php  # Authentication middleware
│       ├── RoleMiddleware.php   # Role-based authorization
│       └── ValidationMiddleware.php # Input validation
├── routes/
│   └── api.php                 # API route definitions
├── database/
│   └── schema.sql              # Database schema
├── index.php                   # Application entry point
├── .htaccess                   # Apache rewrite rules
├── composer.json               # Composer dependencies
└── README.md                   # This file
```

## Prerequisites

- PHP 8.1 or higher
- Composer
- MySQL 5.7+ or MariaDB 10.3+
- Apache with mod_rewrite enabled (or Nginx)

## Installation

1. **Clone or download the project**

2. **Install dependencies**:
   ```bash
   composer install
   ```

3. **Configure environment**:
   ```bash
   cp .env.example .env
   ```
   Edit `.env` with your database credentials and JWT secret.

4. **Create database**:
   ```bash
   mysql -u root -p < database/schema.sql
   ```

5. **Configure web server**:
   
   **Apache**: Ensure mod_rewrite is enabled and `.htaccess` is working.
   
   **Nginx**: Add this configuration:
   ```nginx
   location / {
       try_files $uri $uri/ /index.php?$query_string;
   }
   ```

6. **Set permissions** (if needed):
   ```bash
   chmod -R 755 .
   ```

## Configuration

Edit `.env` file:

```env
APP_NAME=User Management API
APP_ENV=development
APP_TIMEZONE=UTC

DB_HOST=localhost
DB_PORT=3306
DB_NAME=user_management
DB_USER=root
DB_PASSWORD=your_password

JWT_SECRET=your-secret-key-change-this-in-production
JWT_ALGORITHM=HS256
JWT_EXPIRATION=3600
```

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

#### Login
```http
POST /api/auth/login
Content-Type: application/json

{
  "email": "john@example.com",
  "password": "password123"
}
```

**Response**:
```json
{
  "success": true,
  "data": {
    "token": "eyJ0eXAiOiJKV1QiLCJhbGc...",
    "user": {
      "id": 1,
      "username": "johndoe",
      "email": "john@example.com",
      "role": "user"
    }
  },
  "message": "Login successful"
}
```

### Users (Protected - Requires Authentication)

#### Get All Users
```http
GET /api/users
Authorization: Bearer {token}
```

#### Get User by ID
```http
GET /api/users/{id}
Authorization: Bearer {token}
```

#### Create User (Admin Only)
```http
POST /api/users
Authorization: Bearer {token}
Content-Type: application/json

{
  "username": "janedoe",
  "email": "jane@example.com",
  "password": "password123",
  "role_id": 2
}
```

#### Update User (Admin Only)
```http
PUT /api/users/{id}
Authorization: Bearer {token}
Content-Type: application/json

{
  "username": "janedoe",
  "email": "jane@example.com",
  "role_id": 2
}
```

#### Delete User (Admin Only)
```http
DELETE /api/users/{id}
Authorization: Bearer {token}
```

### Roles (Protected - Admin Only)

#### Get All Roles
```http
GET /api/roles
Authorization: Bearer {token}
```

#### Get Role by ID
```http
GET /api/roles/{id}
Authorization: Bearer {token}
```

#### Create Role
```http
POST /api/roles
Authorization: Bearer {token}
Content-Type: application/json

{
  "name": "moderator",
  "permissions": ["users.read", "users.update"]
}
```

#### Update Role
```http
PUT /api/roles/{id}
Authorization: Bearer {token}
Content-Type: application/json

{
  "name": "moderator",
  "permissions": ["users.read", "users.update", "posts.delete"]
}
```

#### Delete Role
```http
DELETE /api/roles/{id}
Authorization: Bearer {token}
```

## Usage Examples

### Register a New User

```bash
curl -X POST http://localhost/api/auth/register \
  -H "Content-Type: application/json" \
  -d '{
    "username": "johndoe",
    "email": "john@example.com",
    "password": "password123"
  }'
```

### Login

```bash
curl -X POST http://localhost/api/auth/login \
  -H "Content-Type: application/json" \
  -d '{
    "email": "john@example.com",
    "password": "password123"
  }'
```

### Get All Users (Authenticated)

```bash
curl -X GET http://localhost/api/users \
  -H "Authorization: Bearer YOUR_JWT_TOKEN"
```

### Create User (Admin Only)

```bash
curl -X POST http://localhost/api/users \
  -H "Authorization: Bearer ADMIN_JWT_TOKEN" \
  -H "Content-Type: application/json" \
  -d '{
    "username": "janedoe",
    "email": "jane@example.com",
    "password": "password123",
    "role_id": 2
  }'
```

## Default Credentials

After running the database schema, you can login with:

- **Email**: admin@example.com
- **Password**: admin123
- **Role**: admin

## Validation Rules

### User Registration/Creation
- `username`: Required, 3-50 characters
- `email`: Required, valid email format
- `password`: Required, minimum 6 characters

### Role Creation
- `name`: Required, 2-50 characters
- `permissions`: Optional, array of permission strings

## Error Responses

All errors follow this format:

```json
{
  "success": false,
  "error": "Error message",
  "errors": {
    "field": ["Field-specific error messages"]
  }
}
```

### HTTP Status Codes

- `200` - Success
- `201` - Created
- `400` - Bad Request
- `401` - Unauthorized
- `403` - Forbidden
- `404` - Not Found
- `409` - Conflict
- `422` - Validation Error
- `500` - Internal Server Error

## Security Features

- **Password Hashing**: Uses PHP's `password_hash()` with bcrypt
- **JWT Authentication**: Secure token-based authentication
- **Role-Based Access Control**: Middleware-based authorization
- **Input Validation**: Comprehensive validation for all inputs
- **SQL Injection Prevention**: Prepared statements with PDO
- **Error Handling**: No sensitive information exposed in production

## Database Schema

### Users Table
- `id` - Primary key
- `username` - Unique username
- `email` - Unique email
- `password` - Hashed password
- `role_id` - Foreign key to roles table
- `created_at` - Timestamp
- `updated_at` - Timestamp

### Roles Table
- `id` - Primary key
- `name` - Unique role name
- `permissions` - JSON array of permissions
- `created_at` - Timestamp
- `updated_at` - Timestamp

## Development

### Running Tests

Currently, manual testing via API clients (Postman, cURL) is recommended.

### Adding New Endpoints

1. Create controller in `src/Controllers/`
2. Add route in `routes/api.php`
3. Apply appropriate middleware

### Adding New Middleware

1. Create middleware class in `src/Middleware/`
2. Implement `handle()` method returning boolean
3. Add to route definition

## Production Considerations

1. **Environment Variables**: Never commit `.env` file
2. **JWT Secret**: Use a strong, random secret key
3. **Database**: Use connection pooling and proper indexing
4. **HTTPS**: Always use HTTPS in production
5. **Error Logging**: Implement proper logging system
6. **Rate Limiting**: Add rate limiting to prevent abuse
7. **CORS**: Configure CORS properly for your frontend
8. **Input Sanitization**: Additional sanitization may be needed
9. **File Uploads**: If adding file uploads, validate and secure properly
10. **Monitoring**: Set up monitoring and alerting

## License

MIT
