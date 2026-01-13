# Node.js API with Middleware

A production-ready Node.js REST API built with Express.js, featuring comprehensive middleware for authentication, validation, and rate limiting. Includes multiple endpoints for users, posts, and comments.

## Features

- **Authentication Middleware**: JWT-based authentication with protected routes
- **Validation Middleware**: Request validation using express-validator
- **Rate Limiting Middleware**: Configurable rate limiting for all routes
- **Multiple Endpoints**: Users, Posts, and Comments with full CRUD operations
- **Error Handling**: Centralized error handling with custom error classes
- **Structured Logging**: File and console logging with different log levels
- **Security**: Helmet, CORS, password hashing
- **Modular Architecture**: Clean separation of concerns

## Project Structure

```
.
├── src/
│   ├── config/                 # Configuration files
│   │   ├── config.js          # Application configuration
│   │   └── database.js         # Database connection
│   ├── controllers/            # Request handlers
│   │   ├── authController.js  # Authentication controllers
│   │   ├── postController.js   # Post controllers
│   │   └── commentController.js # Comment controllers
│   ├── middleware/             # Custom middleware
│   │   ├── auth.js             # Authentication middleware
│   │   ├── validation.js       # Validation middleware
│   │   ├── validators.js       # Validation rules
│   │   ├── rateLimiter.js      # Rate limiting middleware
│   │   └── errorHandler.js     # Error handling middleware
│   ├── models/                 # Database models
│   │   ├── User.js             # User model
│   │   ├── Post.js             # Post model
│   │   └── Comment.js          # Comment model
│   ├── routes/                 # Route definitions
│   │   ├── authRoutes.js       # Authentication routes
│   │   ├── postRoutes.js       # Post routes
│   │   └── commentRoutes.js    # Comment routes
│   ├── services/               # Business logic layer
│   │   ├── authService.js      # Authentication service
│   │   ├── postService.js      # Post service
│   │   └── commentService.js   # Comment service
│   ├── utils/                  # Utility functions
│   │   ├── jwt.js              # JWT utilities
│   │   ├── password.js         # Password hashing utilities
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
   MONGODB_URI=mongodb://localhost:27017/apimiddleware
   JWT_SECRET=your-secret-key-change-this-in-production
   JWT_EXPIRES_IN=24h
   BCRYPT_SALT_ROUNDS=10
   CORS_ORIGINS=http://localhost:3000,http://localhost:3001
   RATE_LIMIT_WINDOW_MS=900000
   RATE_LIMIT_MAX=100
   RATE_LIMIT_AUTH_MAX=5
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

- `POST /api/auth/register` - Register a new user (rate limited: 5 requests/15min)
- `POST /api/auth/login` - Login user (rate limited: 5 requests/15min)
- `GET /api/auth/me` - Get current user profile (requires authentication)

### Posts

- `POST /api/posts` - Create a new post (requires authentication)
- `GET /api/posts` - Get all posts with pagination and filtering (public, optional auth)
- `GET /api/posts/:id` - Get post by ID (public, optional auth)
- `PUT /api/posts/:id` - Update post (requires authentication, owner only)
- `DELETE /api/posts/:id` - Delete post (requires authentication, owner only)

### Comments

- `POST /api/posts/:postId/comments` - Create a comment on a post (requires authentication)
- `GET /api/posts/:postId/comments` - Get comments for a post (public)
- `DELETE /api/comments/:id` - Delete comment (requires authentication, owner only)

## Middleware

### 1. Authentication Middleware

**Location**: `src/middleware/auth.js`

- `authenticate`: Verifies JWT token and attaches user to request
- `optionalAuth`: Optionally authenticates if token is present

**Usage**:
```javascript
router.get('/protected', authenticate, controller.handler);
router.get('/public', optionalAuth, controller.handler);
```

### 2. Validation Middleware

**Location**: `src/middleware/validation.js` and `src/middleware/validators.js`

- Validates request body, params, and query parameters
- Returns formatted error responses
- Uses express-validator for validation rules

**Usage**:
```javascript
router.post('/endpoint', validateCreatePost, validate, controller.handler);
```

### 3. Rate Limiting Middleware

**Location**: `src/middleware/rateLimiter.js`

- `generalLimiter`: Applied to all API routes (100 requests/15min default)
- `authLimiter`: Stricter limit for auth endpoints (5 requests/15min default)
- `createRateLimiter`: Factory function for custom rate limiters

**Usage**:
```javascript
router.post('/login', authLimiter, controller.handler);
```

## Usage Examples

### 1. Register a New User

```bash
curl -X POST http://localhost:3000/api/auth/register \
  -H "Content-Type: application/json" \
  -d '{
    "username": "john_doe",
    "email": "john@example.com",
    "password": "SecurePass123",
    "fullName": "John Doe"
  }'
```

### 2. Login

```bash
curl -X POST http://localhost:3000/api/auth/login \
  -H "Content-Type: application/json" \
  -d '{
    "username": "john_doe",
    "password": "SecurePass123"
  }'
```

### 3. Create a Post (Authenticated)

```bash
curl -X POST http://localhost:3000/api/posts \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer YOUR_TOKEN" \
  -d '{
    "title": "My First Post",
    "content": "This is the content of my post",
    "tags": ["nodejs", "api"]
  }'
```

### 4. Get All Posts

```bash
curl -X GET "http://localhost:3000/api/posts?page=1&limit=10&tag=nodejs"
```

### 5. Create a Comment (Authenticated)

```bash
curl -X POST http://localhost:3000/api/posts/POST_ID/comments \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer YOUR_TOKEN" \
  -d '{
    "content": "Great post!"
  }'
```

## Authentication

Protected endpoints require authentication. Include the JWT token in the Authorization header:

```
Authorization: Bearer YOUR_TOKEN
```

Tokens expire after 24 hours (configurable via `JWT_EXPIRES_IN`).

## Rate Limiting

- **General API routes**: 100 requests per 15 minutes per IP
- **Authentication routes**: 5 requests per 15 minutes per IP
- Rate limit headers are included in responses:
  - `X-RateLimit-Limit`: Maximum requests allowed
  - `X-RateLimit-Remaining`: Remaining requests
  - `X-RateLimit-Reset`: Time when limit resets

## Validation

All endpoints use validation middleware:

- **Request body validation**: Required fields, data types, formats
- **Parameter validation**: MongoDB ObjectId format
- **Query parameter validation**: Pagination, filtering

Validation errors return:
```json
{
  "success": false,
  "message": "Validation failed",
  "errors": [
    {
      "field": "email",
      "message": "Please provide a valid email address",
      "value": "invalid-email"
    }
  ]
}
```

## Error Handling

The API includes comprehensive error handling:

- **Validation errors**: Returns 400 with detailed messages
- **Authentication errors**: Returns 401
- **Authorization errors**: Returns 403
- **Not found errors**: Returns 404
- **Server errors**: Returns 500 (detailed in development, generic in production)

## Logging

Structured logs are written to:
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
- isActive (boolean, default: true)
- timestamps

### Post
- title (required)
- content (required)
- author (reference to User)
- tags (array)
- views (number, default: 0)
- likes (number, default: 0)
- isPublished (boolean, default: true)
- timestamps

### Comment
- content (required)
- author (reference to User)
- post (reference to Post)
- isActive (boolean, default: true)
- timestamps

## Configuration

All configuration is managed through environment variables. See `.env.example` for all available options.

## Security Features

1. **Password Hashing**: Bcrypt with configurable salt rounds
2. **JWT Tokens**: Signed tokens with expiration
3. **Helmet**: Security headers
4. **CORS**: Configurable cross-origin resource sharing
5. **Rate Limiting**: Prevents abuse
6. **Input Validation**: All inputs validated and sanitized
7. **SQL Injection Protection**: Mongoose ODM prevents injection attacks

## License

MIT
