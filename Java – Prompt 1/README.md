# Spring Boot REST API

A production-ready Spring Boot REST API with JWT authentication, CRUD operations, validation, and comprehensive error handling. Built using Spring Security, Spring Data JPA, and best practices.

## Features

- **JWT Authentication**: Secure token-based authentication
- **CRUD Operations**: Full Create, Read, Update, Delete for items
- **Request Validation**: Bean Validation with detailed error messages
- **Global Exception Handling**: Centralized error handling with @RestControllerAdvice
- **Role-Based Access**: User and Admin roles
- **Pagination**: Pageable endpoints with sorting and filtering
- **Security**: Spring Security with JWT filters
- **Database**: H2 (development) / PostgreSQL (production)

## Project Structure

```
src/main/java/com/example/restapi/
├── RestApiApplication.java          # Main application class
├── config/                          # Configuration classes
│   ├── SecurityConfig.java         # Spring Security configuration
│   └── DataInitializer.java        # Data initialization
├── controller/                      # REST controllers
│   ├── AuthController.java        # Authentication endpoints
│   └── ItemController.java         # Item CRUD endpoints
├── dto/                            # Data Transfer Objects
│   ├── UserDTO.java               # User DTO
│   ├── ItemDTO.java               # Item DTO
│   ├── LoginRequest.java          # Login request DTO
│   └── JwtResponse.java           # JWT response DTO
├── entity/                         # JPA entities
│   ├── User.java                  # User entity
│   ├── Role.java                  # Role entity
│   └── Item.java                  # Item entity
├── repository/                     # JPA repositories
│   ├── UserRepository.java        # User repository
│   ├── RoleRepository.java        # Role repository
│   └── ItemRepository.java        # Item repository
├── security/                       # Security components
│   ├── JwtAuthenticationFilter.java # JWT filter
│   └── JwtAuthenticationEntryPoint.java # Auth entry point
├── service/                        # Business logic layer
│   ├── AuthService.java           # Authentication service
│   ├── ItemService.java           # Item service
│   └── UserDetailsServiceImpl.java # User details service
├── util/                           # Utility classes
│   └── JwtUtil.java               # JWT utility
└── exception/                       # Exception handling
    └── GlobalExceptionHandler.java # Global exception handler
```

## Prerequisites

- Java 17 or higher
- Maven 3.6+
- H2 Database (embedded) or PostgreSQL

## Installation

1. **Clone the repository** (or navigate to the project directory)

2. **Build the project**:
   ```bash
   mvn clean install
   ```

3. **Run the application**:
   ```bash
   mvn spring-boot:run
   ```

The API will be available at `http://localhost:8080`

## Configuration

Edit `src/main/resources/application.properties`:

```properties
# JWT Configuration
jwt.secret=your-secret-key-change-this-in-production
jwt.expiration=86400000

# Database (H2 for development)
spring.datasource.url=jdbc:h2:mem:testdb

# Database (PostgreSQL for production)
# spring.datasource.url=jdbc:postgresql://localhost:5432/restapi
# spring.datasource.username=postgres
# spring.datasource.password=password
```

## API Endpoints

### Authentication

- `POST /api/auth/register` - Register a new user
- `POST /api/auth/login` - Login and get JWT token
- `GET /api/auth/me` - Get current user profile

### Items (CRUD)

- `POST /api/items` - Create a new item (requires authentication)
- `GET /api/items` - Get all items with pagination (requires authentication)
- `GET /api/items/:id` - Get item by ID (requires authentication)
- `PUT /api/items/:id` - Update an item (requires authentication)
- `DELETE /api/items/:id` - Delete an item (requires authentication)

## Usage Examples

### 1. Register a New User

```bash
curl -X POST http://localhost:8080/api/auth/register \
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
curl -X POST http://localhost:8080/api/auth/login \
  -H "Content-Type: application/json" \
  -d '{
    "username": "john_doe",
    "password": "SecurePass123"
  }'
```

Response:
```json
{
  "token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...",
  "type": "Bearer",
  "id": 1,
  "username": "john_doe",
  "email": "john@example.com",
  "roles": ["ROLE_USER"]
}
```

### 3. Create an Item

```bash
curl -X POST http://localhost:8080/api/items \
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
curl -X GET "http://localhost:8080/api/items?page=0&size=10&sortBy=createdAt&sortDir=DESC" \
  -H "Authorization: Bearer YOUR_TOKEN"
```

### 5. Update an Item

```bash
curl -X PUT http://localhost:8080/api/items/1 \
  -H "Content-Type: application/json" \
  -H "Authorization: Bearer YOUR_TOKEN" \
  -d '{
    "price": 899.99,
    "quantity": 5
  }'
```

## Authentication

All item endpoints require authentication. Include the JWT token in the Authorization header:

```
Authorization: Bearer YOUR_TOKEN
```

Tokens expire after 24 hours (configurable via `jwt.expiration`).

## Validation

The API uses Bean Validation annotations:

- `@NotBlank` - Field cannot be blank
- `@Size` - String length constraints
- `@Email` - Email format validation
- `@DecimalMin` - Minimum decimal value
- `@Min` - Minimum integer value

Validation errors return:
```json
{
  "timestamp": "2024-01-01T12:00:00",
  "status": 400,
  "message": "Validation failed",
  "errors": {
    "email": "Email must be valid",
    "password": "Password must be at least 8 characters"
  }
}
```

## Error Handling

Global exception handler provides consistent error responses:

- **Validation Errors**: 400 with field-level errors
- **Runtime Exceptions**: 400 with error message
- **Generic Exceptions**: 500 with error message

## Database

### Development (H2)
- In-memory database
- Access console at: http://localhost:8080/h2-console
- JDBC URL: `jdbc:h2:mem:testdb`
- Username: `sa`
- Password: (empty)

### Production (PostgreSQL)
Update `application.properties` or use `application-prod.properties`:
```properties
spring.datasource.url=jdbc:postgresql://localhost:5432/restapi
spring.datasource.username=postgres
spring.datasource.password=password
spring.jpa.database-platform=org.hibernate.dialect.PostgreSQLDialect
```

## Security Features

1. **Password Hashing**: BCrypt with automatic salt generation
2. **JWT Tokens**: Signed tokens with expiration
3. **Spring Security**: Comprehensive security framework
4. **CORS**: Configurable cross-origin resource sharing
5. **Input Validation**: Bean Validation on all DTOs
6. **SQL Injection Protection**: JPA/Hibernate prevents injection

## Logging

Logs are written to:
- **Console**: All log levels
- **File**: `logs/application.log` (if configured)

## Running with Profiles

### Development
```bash
mvn spring-boot:run -Dspring-boot.run.profiles=dev
```

### Production
```bash
mvn spring-boot:run -Dspring-boot.run.profiles=prod
```

## Building for Production

```bash
mvn clean package
java -jar target/spring-boot-rest-api-1.0.0.jar
```

## License

MIT
