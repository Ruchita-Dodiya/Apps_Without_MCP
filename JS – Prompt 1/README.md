# Express REST API

A production-ready Node.js REST API built with Express.js, featuring authentication, CRUD operations, validation middleware, and comprehensive error handling. Organized in a clean layered architecture.

## Features

- **Authentication**: JWT-based authentication with password hashing
- **CRUD Operations**: Full Create, Read, Update, Delete operations for items
- **Validation**: Request validation using express-validator
- **Error Handling**: Comprehensive error handling middleware
- **Security**: Helmet, CORS, rate limiting
- **Logging**: Structured logging with file and console output
- **Layered Architecture**: Routes, Controllers, Services, Utils separation
- **Database**: MongoDB with Mongoose ODM

## Project Structure

```
.
├── src/
│   ├── config/                 # Configuration files
│   │   ├── config.js          # Application configuration
│   │   └── database.js        # Database connection
│   ├── controllers/           # Request handlers
│   │   ├── authController.js  # Authentication controllers
│   │   └── itemController.js  # Item CRUD controllers
│   ├── middleware/            # Custom middleware
│   │   ├── auth.js            # Authentication middleware
│   │   ├── validation.js      # Validation middleware
│   │   ├── validators.js      # Validation rules
│   │   └── errorHandler.js    # Error handling middleware
│   ├── models/                # Database models
│   │   ├── User.js            # User model
│   │   └── Item.js            # Item model
│   ├── routes/                # Route definitions
│   │   ├── authRoutes.js      # Authentication routes
│   │   └── itemRoutes.js      # Item routes
│   ├── services/              # Business logic layer
│   │   ├── authService.js     # Authentication service
│   │   └── itemService.js     # Item service
│   ├── utils/                 # Utility functions
│   │   ├── jwt.js             # JWT utilities
│   │   ├── password.js         # Password hashing utilities
│   │   └── logger.js           # Logging utility
│   └── server.js              # Application entry point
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

1. **Clone the repository** (or navigate to the project directory)

2. **Install dependencies**:
   ```bash
   npm install
   ```

3. **Create a `.env` file** in the root directory:
   ```env
   NODE_ENV=development
   PORT=3000
   MONGODB_URI=mongodb://localhost:27017/restapi
   JWT_SECRET=your-secret-key-change-this-in-production
   JWT_EXPIRES_IN=24h
   BCRYPT_SALT_ROUNDS=10
   CORS_ORIGINS=http://localhost:3000,http://localhost:3001
   RATE_LIMIT_WINDOW_MS=900000
   RATE_LIMIT_MAX=100
   ```

4. **Start MongoDB** (if running locally):
   ```bash
   mongod
   ```

   Or use MongoDB Atlas cloud instance and update `MONGODB_URI` in `.env`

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
- `GET /api/auth/me` - Get current user profile (requires authentication)

### Items (CRUD)

- `POST /api/items` - Create a new item (requires authentication)
- `GET /api/items` - Get all items with pagination and filtering (requires authentication)
- `GET /api/items/:id` - Get item by ID (requires authentication)
- `PUT /api/items/:id` - Update an item (requires authentication, owner or admin)
- `DELETE /api/items/:id` - Delete an item (requires authentication, owner or admin)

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

Response:
```json
{
  "success": true,
  "message": "User registered successfully",
  "data": {
    "user": {
      "_id": "...",
      "username": "john_doe",
      "email": "john@example.com",
      "fullName": "John Doe",
      "role": "user",
      "isActive": true
    },
    "token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9..."
  }
}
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

### 3. Create an Item

```bash
curl -X POST http://localhost:3000/api/items \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer YOUR_TOKEN" \
  -d '{
    "title": "Laptop",
    "description": "High-performance laptop",
    "price": 999.99,
    "category": "Electronics",
    "inStock": true,
    "quantity": 10
  }'
```

### 4. Get All Items

```bash
curl -X GET "http://localhost:3000/api/items?page=1&limit=10&category=Electronics" \
  -H "Authorization: Bearer YOUR_TOKEN"
```

### 5. Update an Item

```bash
curl -X PUT http://localhost:3000/api/items/ITEM_ID \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer YOUR_TOKEN" \
  -d '{
    "price": 899.99,
    "quantity": 5
  }'
```

### 6. Delete an Item

```bash
curl -X DELETE http://localhost:3000/api/items/ITEM_ID \
  -H "Authorization: Bearer YOUR_TOKEN"
```

## Authentication

All item endpoints require authentication. Include the JWT token in the Authorization header:

```
Authorization: Bearer YOUR_TOKEN
```

Tokens expire after 24 hours (configurable via `JWT_EXPIRES_IN`).

## Query Parameters

### Get Items Endpoint

- `page` - Page number (default: 1)
- `limit` - Items per page (default: 10, max: 100)
- `category` - Filter by category
- `inStock` - Filter by stock status (true/false)
- `search` - Text search in title and description
- `sortBy` - Field to sort by (default: createdAt)
- `sortOrder` - Sort order: asc or desc (default: desc)

Example:
```
GET /api/items?page=1&limit=20&category=Electronics&inStock=true&search=laptop&sortBy=price&sortOrder=asc
```

## Validation Rules

### User Registration
- Username: 3-50 characters, alphanumeric and underscores only
- Email: Valid email format
- Password: Minimum 8 characters, must contain uppercase, lowercase, and number
- Full Name: Optional, max 100 characters

### Item Creation/Update
- Title: Required, 1-200 characters
- Description: Optional, max 1000 characters
- Price: Required, must be positive number
- Category: Optional, max 50 characters
- Quantity: Optional, non-negative integer
- inStock: Optional boolean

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

## Database

The application uses MongoDB with Mongoose ODM. Models include:

- **User**: Authentication and user management
- **Item**: CRUD operations for items

### User Model Fields
- username (unique, required)
- email (unique, required)
- password (hashed, required)
- fullName (optional)
- role (user/admin, default: user)
- isActive (boolean, default: true)
- timestamps (createdAt, updatedAt)

### Item Model Fields
- title (required)
- description (optional)
- price (required, number)
- category (optional)
- inStock (boolean, default: true)
- quantity (number, default: 0)
- createdBy (reference to User)
- timestamps (createdAt, updatedAt)

## Development

### Code Organization

- **Routes**: Define API endpoints and apply middleware
- **Controllers**: Handle HTTP requests and responses
- **Services**: Business logic and data access
- **Models**: Database schemas and models
- **Middleware**: Request processing (auth, validation, errors)
- **Utils**: Reusable utility functions

### Adding New Features

1. Create model in `src/models/`
2. Create service in `src/services/`
3. Create controller in `src/controllers/`
4. Create routes in `src/routes/`
5. Add validation rules in `src/middleware/validators.js`
6. Register routes in `src/server.js`

## Testing

```bash
npm test
```

## Production Considerations

1. **Environment Variables**: Use strong JWT_SECRET
2. **Database**: Use MongoDB Atlas or managed MongoDB
3. **HTTPS**: Use HTTPS in production
4. **Monitoring**: Set up application monitoring
5. **Logging**: Configure centralized logging
6. **Rate Limiting**: Adjust based on your needs
7. **CORS**: Configure allowed origins properly

## License

MIT
