# PHP Feature Flags API

A production-ready PHP backend for managing feature flags with configuration file support, access rule validation, and runtime enable/disable capabilities.

## Features

- **Configuration File Support**: Define feature flags in JSON configuration files
- **Runtime Management**: Enable/disable features via API
- **Access Rule Validation**: Support for multiple access rule types
  - Boolean enable/disable
  - Percentage rollout
  - User whitelist
  - Role-based access
  - Environment-based access
  - Date range restrictions
  - Custom rules
- **Database Override**: Database settings override config file
- **Caching**: Configurable caching for performance
- **Middleware**: Feature flag middleware for route protection
- **Comprehensive Logging**: Detailed logging of feature flag checks

## Project Structure

```
.
├── src/
│   ├── Core/                    # Core framework classes
│   │   ├── Config.php          # Configuration management
│   │   ├── Database.php        # Database connection
│   │   ├── Router.php          # Routing system
│   │   ├── Response.php        # Response formatting
│   │   ├── Logger.php          # Logging system
│   │   └── ErrorHandler.php    # Error handling
│   ├── Controllers/            # Request handlers
│   │   ├── FeatureFlagController.php # Feature flag endpoints
│   │   └── HealthController.php  # Health check
│   ├── Models/                 # Data models
│   │   └── FeatureFlag.php     # Feature flag model
│   ├── Services/               # Business logic
│   │   ├── FeatureFlagService.php # Feature flag service
│   │   ├── FeatureFlagConfigLoader.php # Config file loader
│   │   └── AccessRuleValidator.php # Access rule validation
│   └── Middleware/             # Middleware classes
│       └── FeatureFlagMiddleware.php # Feature flag middleware
├── config/
│   └── features.json           # Feature flag configuration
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
   Edit `.env` with your database credentials.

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
   mkdir -p logs config
   chmod 755 logs config
   ```

## Configuration

### Environment Variables

Edit `.env` file:

```env
APP_NAME=Feature Flags API
APP_ENV=development
APP_TIMEZONE=UTC

DB_HOST=localhost
DB_PORT=3306
DB_NAME=feature_flags
DB_USER=root
DB_PASSWORD=your_password

FEATURES_CONFIG_FILE=config/features.json
FEATURES_CACHE_ENABLED=true
FEATURES_CACHE_TTL=300
```

### Feature Flag Configuration File

Edit `config/features.json`:

```json
{
  "feature_name": {
    "enabled": true,
    "description": "Feature description",
    "rules": {
      "enabled": true,
      "percentage": 50,
      "users": [1, 2, 3],
      "roles": ["admin", "premium"],
      "environments": ["development", "staging"],
      "date_range": {
        "start": "2024-01-01",
        "end": "2024-12-31"
      }
    }
  }
}
```

## API Endpoints

### Check Feature Flag

```http
GET /api/features/{name}/check?user_id=123&user_role=admin
```

**Response** (200 OK):
```json
{
  "success": true,
  "data": {
    "name": "new_feature",
    "enabled": true
  }
}
```

### Get Feature Flag Details

```http
GET /api/features/{name}
```

**Response** (200 OK):
```json
{
  "success": true,
  "data": {
    "name": "new_feature",
    "enabled": true,
    "description": "New feature flag",
    "rules": {
      "enabled": true,
      "percentage": 50
    },
    "source": "config"
  }
}
```

### List All Feature Flags

```http
GET /api/features
```

### Enable Feature Flag

```http
POST /api/features/{name}/enable
Content-Type: application/json

{
  "description": "Optional description",
  "rules": {
    "enabled": true,
    "percentage": 100
  }
}
```

### Disable Feature Flag

```http
POST /api/features/{name}/disable
```

### Update Feature Flag Rules

```http
PUT /api/features/{name}/rules
Content-Type: application/json

{
  "rules": {
    "enabled": true,
    "percentage": 75,
    "roles": ["admin"]
  }
}
```

### Health Check

```http
GET /health
```

## Usage Examples

### Check if Feature is Enabled

```bash
curl "http://localhost/api/features/new_feature/check?user_id=123&user_role=admin"
```

### Enable a Feature

```bash
curl -X POST http://localhost/api/features/new_feature/enable \
  -H "Content-Type: application/json" \
  -d '{
    "description": "Enable new feature",
    "rules": {
      "enabled": true,
      "percentage": 100
    }
  }'
```

### Disable a Feature

```bash
curl -X POST http://localhost/api/features/new_feature/disable
```

### Update Feature Rules

```bash
curl -X PUT http://localhost/api/features/new_feature/rules \
  -H "Content-Type: application/json" \
  -d '{
    "rules": {
      "enabled": true,
      "percentage": 50,
      "roles": ["admin", "premium"]
    }
  }'
```

## Access Rule Types

### 1. Boolean Enable/Disable

```json
{
  "rules": {
    "enabled": true
  }
}
```

### 2. Percentage Rollout

```json
{
  "rules": {
    "enabled": true,
    "percentage": 50
  }
}
```

Rolls out to 50% of users based on consistent hashing.

### 3. User Whitelist

```json
{
  "rules": {
    "enabled": true,
    "users": [1, 2, 3, 100]
  }
}
```

Only enabled for specific user IDs.

### 4. Role-Based Access

```json
{
  "rules": {
    "enabled": true,
    "roles": ["admin", "premium", "moderator"]
  }
}
```

Only enabled for users with specific roles.

### 5. Environment-Based Access

```json
{
  "rules": {
    "enabled": true,
    "environments": ["development", "staging"]
  }
}
```

Only enabled in specific environments.

### 6. Date Range

```json
{
  "rules": {
    "enabled": true,
    "date_range": {
      "start": "2024-01-01",
      "end": "2024-12-31"
    }
  }
}
```

Only enabled within date range.

### 7. Combined Rules

```json
{
  "rules": {
    "enabled": true,
    "percentage": 50,
    "roles": ["premium"],
    "environments": ["production"],
    "date_range": {
      "start": "2024-01-01",
      "end": "2024-12-31"
    }
  }
}
```

All rules must pass for feature to be enabled.

## Using Feature Flag Middleware

Protect routes with feature flags:

```php
$router->get('/api/protected/new-feature', function() {
    // This route is only accessible if 'new_feature' is enabled
}, [
    new FeatureFlagMiddleware('new_feature'),
]);
```

## Priority Order

1. **Database** - Runtime overrides (highest priority)
2. **Config File** - Default configuration (fallback)

If a feature flag exists in the database, it takes precedence over the config file.

## Logging

All feature flag checks are logged:

```
[2024-01-01 12:00:00] [INFO] Feature flag enabled {"name":"new_feature"}
[2024-01-01 12:00:01] [DEBUG] Feature flags loaded from config file {"file":"config/features.json","count":4}
[2024-01-01 12:00:02] [DEBUG] Access rule validation failed {"rule_type":"percentage","rule_value":50}
```

## Error Responses

All errors follow this format:

```json
{
  "success": false,
  "error": "Error message"
}
```

### HTTP Status Codes

- `200` - Success
- `400` - Bad Request
- `403` - Forbidden (feature not enabled)
- `404` - Not Found
- `500` - Internal Server Error

## Database Schema

### feature_flags Table
- `id` - Primary key
- `name` - Feature flag name (unique)
- `is_enabled` - Whether feature is enabled
- `description` - Feature description
- `access_rules` - JSON array of access rules
- `created_at` - Timestamp
- `updated_at` - Timestamp

## Production Considerations

1. **Environment Variables**: Never commit `.env` file
2. **Database**: Use connection pooling and proper indexing
3. **HTTPS**: Always use HTTPS in production
4. **Caching**: Enable caching for better performance
5. **Monitoring**: Set up monitoring and alerting
6. **Backup**: Regular database backups
7. **Rate Limiting**: Add rate limiting to prevent abuse
8. **Authentication**: Add authentication for management endpoints
9. **Audit Logging**: Log all feature flag changes
10. **Feature Flag Cleanup**: Periodically clean up unused feature flags

## Testing Feature Flags

### Test Percentage Rollout

```bash
# Test with different user IDs to see percentage distribution
for i in {1..100}; do
  curl "http://localhost/api/features/new_feature/check?user_id=$i"
done
```

### Test Role-Based Access

```bash
curl "http://localhost/api/features/premium_feature/check?user_role=admin"
curl "http://localhost/api/features/premium_feature/check?user_role=user"
```

### Test Date Range

```bash
# Feature will only be enabled if current date is within range
curl "http://localhost/api/features/gradual_rollout/check"
```

## License

MIT
