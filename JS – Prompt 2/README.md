# User Accounts & Permissions API

A production-ready Node.js backend for managing user accounts and permissions with JWT authentication, role-based access control (RBAC), and comprehensive validation.

## Features

- **JWT Authentication**: Access and refresh tokens with configurable expiration
- **Password Security**: Bcrypt hashing with configurable salt rounds and strength validation
- **Role-Based Access Control (RBAC)**: Roles and permissions system
- **Request Validation**: Comprehensive validation using express-validator
- **Centralized Error Handling**: Custom error classes and global error handler
- **Configuration Management**: Environment-based configuration with sensible defaults
- **Structured Logging**: File and console logging with different log levels
- **Security**: Helmet, CORS, rate limiting

## Project Structure

```
.
├── src/
│   ├── config/                 # Configuration files
│   │   ├── config.js          # Application configuration
│   │   └── database.js         # Database connection
│   ├── controllers/           # Request handlers
│   │   ├── authController.js   # Authentication controllers
│   │   ├── userController.js   # User management controllers
│   │   ├── roleController.js   # Role management controllers
│   │   └── permissionController.js # Permission controllers
│   ├── middleware/             # Custom middleware
│   │   ├── auth.js             # Authentication & authorization
│   │   ├── validation.js       # Validation middleware
│   │   ├── validators.js       # Validation rules
│   │   └── errorHandler.js     # Error handling middleware
│   ├── models/                 # Database models
│   │   ├── User.js             # User model
│   │   ├── Role.js             # Role model
│   │   └── Permission.js       # Permission model
│   ├── routes/                 # Route definitions
│   │   ├── authRoutes.js       # Authentication routes
│   │   ├── userRoutes.js       # User routes
│   │   ├── roleRoutes.js       # Role routes
│   │   └── permissionRoutes.js # Permission routes
│   ├── services/                # Business logic layer
│   │   ├── authService.js      # Authentication service
│   │   ├── userService.js       # User management service
│   │   ├── roleService.js       # Role management service
│   │   └── permissionService.js # Permission service
│   ├── utils/                  # Utility functions
│   │   ├── jwt.js              # JWT utilities
│   │   ├── password.js          # Password hashing utilities
│   │   └── logger.js           # Logging utility
│   └── server.js               # Application entry point
├── logs/                       # Log files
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
   MONGODB_URI=mongodb://localhost:27017/userpermissions
   JWT_SECRET=your-secret-key-change-this-in-production
   JWT_EXPIRES_IN=24h
   JWT_REFRESH_EXPIRES_IN=7d
   BCRYPT_SALT_ROUNDS=10
   CORS_ORIGINS=http://localhost:3000,http://localhost:3001
   RATE_LIMIT_WINDOW_MS=900000
   RATE_LIMIT_MAX=100
   PASSWORD_MIN_LENGTH=8
   PASSWORD_REQUIRE_UPPERCASE=true
   PASSWORD_REQUIRE_LOWERCASE=true
   PASSWORD_REQUIRE_NUMBERS=true
   PASSWORD_REQUIRE_SPECIAL=true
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

### Authentication

- `POST /api/auth/register` - Register a new user
- `POST /api/auth/login` - Login user
- `POST /api/auth/refresh` - Refresh access token
- `GET /api/auth/me` - Get current user profile (requires authentication)

### Users

- `GET /api/users` - Get all users (requires authentication)
- `GET /api/users/:id` - Get user by ID (requires authentication)
- `PUT /api/users/:id` - Update user (self or admin)
- `POST /api/users/:id/roles` - Assign roles to user (admin only)
- `DELETE /api/users/:id` - Deactivate user (admin only)

### Roles

- `GET /api/roles` - Get all roles (admin only)
- `GET /api/roles/:id` - Get role by ID (admin only)
- `POST /api/roles` - Create a new role (admin only)
- `PUT /api/roles/:id` - Update role (admin only)
- `DELETE /api/roles/:id` - Delete role (admin only)

### Permissions

- `GET /api/permissions` - Get all permissions (admin only)
- `GET /api/permissions/:id` - Get permission by ID (admin only)
- `POST /api/permissions` - Create a new permission (admin only)
- `PUT /api/permissions/:id` - Update permission (admin only)
- `DELETE /api/permissions/:id` - Delete permission (admin only)

## Usage Examples

### 1. Register a New User

```bash
curl -X POST http://localhost:3000/api/auth/register \
  -H "Content-Type: application/json" \
  -d '{
    "username": "john_doe",
    "email": "john@example.com",
    "password": "SecurePass123!",
    "fullName": "John Doe"
  }'
```

### 2. Login

```bash
curl -X POST http://localhost:3000/api/auth/login \
  -H "Content-Type: application/json" \
  -d '{
    "username": "john_doe",
    "password": "SecurePass123!"
  }'
```

### 3. Create a Permission (Admin)

```bash
curl -X POST http://localhost:3000/api/permissions \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer YOUR_TOKEN" \
  -d '{
    "name": "users_manage",
    "description": "Manage users",
    "resource": "users",
    "action": "manage"
  }'
```

### 4. Create a Role (Admin)

```bash
curl -X POST http://localhost:3000/api/roles \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer YOUR_TOKEN" \
  -d '{
    "name": "manager",
    "description": "Manager role",
    "permissionIds": ["PERMISSION_ID_1", "PERMISSION_ID_2"]
  }'
```

### 5. Assign Roles to User (Admin)

```bash
curl -X POST http://localhost:3000/api/users/USER_ID/roles \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer YOUR_TOKEN" \
  -d '{
    "roleIds": ["ROLE_ID_1", "ROLE_ID_2"]
  }'
```

## Authentication

All protected endpoints require authentication. Include the JWT token in the Authorization header:

```
Authorization: Bearer YOUR_ACCESS_TOKEN
```

Tokens expire after 24 hours (configurable via `JWT_EXPIRES_IN`). Use the refresh token endpoint to get a new access token.

## Password Policy

The system enforces configurable password requirements:
- Minimum length (default: 8 characters)
- Uppercase letters (optional)
- Lowercase letters (optional)
- Numbers (optional)
- Special characters (optional)

Configure in `.env` file.

## Error Handling

The API returns consistent error responses:

```json
{
  "success": false,
  "message": "Error message",
  "errors": [
    {
      "field": "email",
      "message": "Please provide a valid email address"
    }
  ]
}
```

Common HTTP status codes:
- `200` - Success
- `201` - Created
- `400` - Bad Request (validation errors)
- `401` - Unauthorized (authentication required)
- `403` - Forbidden (insufficient permissions)
- `404` - Not Found
- `500` - Internal Server Error

## Security Features

1. **Password Hashing**: Bcrypt with configurable salt rounds
2. **JWT Tokens**: Signed tokens with expiration
3. **Helmet**: Security headers
4. **CORS**: Configurable cross-origin resource sharing
5. **Rate Limiting**: Prevents abuse (100 requests per 15 minutes by default)
6. **Input Validation**: All inputs validated and sanitized
7. **SQL Injection Protection**: Mongoose ODM prevents injection attacks

## Logging

Logs are written to:
- **Console**: All log levels in development
- **File**: `logs/app.log` with structured format

Log format:
```
[YYYY-MM-DDTHH:mm:ss.sssZ] [LEVEL] message
```

## Database Models

### User
- username (unique, required)
- email (unique, required)
- password (hashed, required)
- fullName (optional)
- roles (array of Role references)
- isActive (boolean, default: true)
- lastLogin (date)
- timestamps (createdAt, updatedAt)

### Role
- name (unique, required)
- description (optional)
- permissions (array of Permission references)
- isActive (boolean, default: true)
- timestamps (createdAt, updatedAt)

### Permission
- name (unique, required)
- description (optional)
- resource (required, e.g., "users", "roles")
- action (required, enum: create, read, update, delete, manage)
- isActive (boolean, default: true)
- timestamps (createdAt, updatedAt)

## Configuration

All configuration is managed through environment variables. See `.env.example` for all available options.

## License

MIT
