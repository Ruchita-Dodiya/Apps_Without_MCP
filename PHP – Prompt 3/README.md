# PHP Webhook Verifier Service

A production-ready PHP service for receiving and verifying webhooks from external systems with signature validation, comprehensive event logging, and automatic retry handling for failed webhooks.

## Features

- **Webhook Reception**: Receive webhooks from multiple external systems
- **Signature Verification**: HMAC-based signature validation (SHA256, SHA1, SHA512)
- **Event Logging**: Comprehensive logging of all webhook events
- **Retry Mechanism**: Automatic retry with exponential backoff for failed webhooks
- **Multi-Source Support**: Configure different webhook sources with individual secrets
- **Event Filtering**: Allow/deny specific event types per source
- **Status Tracking**: Track webhook processing status (pending, processing, processed, failed, retrying)
- **Database Persistence**: Store all webhook events for audit and retry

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
│   │   ├── WebhookController.php # Webhook endpoints
│   │   └── HealthController.php  # Health check
│   ├── Models/                 # Data models
│   │   ├── WebhookEvent.php    # Webhook event model
│   │   └── WebhookConfig.php   # Webhook configuration model
│   └── Services/               # Business logic
│       ├── SignatureVerifier.php # Signature verification
│       └── WebhookProcessor.php  # Webhook processing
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
   Edit `.env` with your database credentials and webhook settings.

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
   mkdir -p logs
   chmod 755 logs
   ```

## Configuration

Edit `.env` file:

```env
APP_NAME=Webhook Verifier
APP_ENV=development
APP_TIMEZONE=UTC

DB_HOST=localhost
DB_PORT=3306
DB_NAME=webhook_verifier
DB_USER=root
DB_PASSWORD=your_password

# Webhook Configuration
WEBHOOK_MAX_RETRIES=3              # Maximum retry attempts
WEBHOOK_RETRY_DELAY=60             # Base retry delay in seconds
WEBHOOK_RETRY_BACKOFF=2.0          # Exponential backoff multiplier
WEBHOOK_SIGNATURE_HEADER=X-Webhook-Signature

# Logging Configuration
LOGGING_ENABLED=true
LOG_FILE=logs/webhook_verifier.log
```

## Webhook Configuration

Configure webhook sources in the database:

```sql
INSERT INTO webhook_configs (source, secret, signature_algorithm, allowed_events) VALUES
('stripe', 'whsec_your_stripe_secret', 'sha256', '["payment.succeeded", "payment.failed"]'),
('github', 'your_github_secret', 'sha256', '["push", "pull_request"]');
```

## API Endpoints

### Receive Webhook

```http
POST /api/webhooks/{source}
Content-Type: application/json
X-Webhook-Signature: sha256=signature_hash

{
  "event": "payment.succeeded",
  "data": {
    "id": "evt_123",
    "amount": 1000
  }
}
```

**Success Response** (200 OK):
```json
{
  "success": true,
  "message": "Webhook received and processed",
  "data": {
    "webhook_id": "WH202401011200001234",
    "status": "processed",
    "event": {
      "id": 1,
      "webhook_id": "WH202401011200001234",
      "source": "stripe",
      "event_type": "payment.succeeded",
      "status": "processed"
    }
  }
}
```

### Get Webhook Event

```http
GET /api/webhooks/{id}
```

### List Webhook Events

```http
GET /api/webhooks?limit=50&offset=0&status=processed&source=stripe
```

**Query Parameters**:
- `limit`: Number of records to return (default: 50)
- `offset`: Number of records to skip (default: 0)
- `status`: Filter by status (pending, processing, processed, failed, retrying)
- `source`: Filter by source

### Retry Failed Webhook

```http
POST /api/webhooks/{id}/retry
```

### Process Pending Retries

```http
POST /api/webhooks/retry/pending
```

### Health Check

```http
GET /health
```

## Usage Examples

### Receive Webhook from Stripe

```bash
curl -X POST http://localhost/api/webhooks/stripe \
  -H "Content-Type: application/json" \
  -H "X-Webhook-Signature: sha256=calculated_signature" \
  -d '{
    "event": "payment.succeeded",
    "data": {
      "id": "evt_123",
      "amount": 1000
    }
  }'
```

### Receive Webhook from GitHub

```bash
curl -X POST http://localhost/api/webhooks/github \
  -H "Content-Type: application/json" \
  -H "X-Webhook-Signature: sha256=calculated_signature" \
  -d '{
    "type": "push",
    "repository": {
      "name": "my-repo"
    }
  }'
```

### Check Webhook Status

```bash
curl http://localhost/api/webhooks/1
```

### Retry Failed Webhook

```bash
curl -X POST http://localhost/api/webhooks/1/retry
```

### Process All Pending Retries

```bash
curl -X POST http://localhost/api/webhooks/retry/pending
```

## Signature Verification

The service supports multiple signature formats:

1. **HMAC-SHA256** (default): `sha256=signature_hash`
2. **HMAC-SHA1**: `sha1=signature_hash`
3. **HMAC-SHA512**: `sha512=signature_hash`
4. **Simple format**: `signature_hash` (uses SHA256)

### Calculating Signature

For testing, you can calculate the signature:

```php
$payload = '{"event":"payment.succeeded","data":{"id":"evt_123"}}';
$secret = 'your_webhook_secret';
$signature = hash_hmac('sha256', $payload, $secret);
// Use: sha256=$signature
```

## Webhook States

1. **pending**: Webhook received, waiting to be processed
2. **processing**: Webhook is currently being processed
3. **processed**: Webhook processed successfully
4. **failed**: Webhook processing failed
5. **retrying**: Webhook is being retried

## Retry Mechanism

### Automatic Retry

Failed webhooks are automatically retried with exponential backoff:

- **Retry 1**: After 60 seconds (base delay)
- **Retry 2**: After 120 seconds (60 * 2^1)
- **Retry 3**: After 240 seconds (60 * 2^2)

### Manual Retry

You can manually retry a failed webhook:

```bash
curl -X POST http://localhost/api/webhooks/{id}/retry
```

### Process Pending Retries

Process all pending retries:

```bash
curl -X POST http://localhost/api/webhooks/retry/pending
```

## Logging

All webhook activities are logged to `logs/webhook_verifier.log`:

```
[2024-01-01 12:00:00] [INFO] Webhook received {"webhook_id":"WH202401011200001234","source":"stripe","event_type":"payment.succeeded"}
[2024-01-01 12:00:00] [DEBUG] Signature verification successful {"algorithm":"sha256"}
[2024-01-01 12:00:01] [INFO] Webhook processed successfully {"webhook_id":"WH202401011200001234","source":"stripe","event_type":"payment.succeeded"}
```

For failures:

```
[2024-01-01 12:00:00] [WARNING] Signature verification failed {"algorithm":"sha256"}
[2024-01-01 12:00:01] [ERROR] Webhook processing failed {"webhook_id":"WH202401011200001234","source":"stripe","error":"Invalid webhook signature"}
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
- `400` - Bad Request (invalid payload, signature, etc.)
- `404` - Not Found
- `500` - Internal Server Error

## Database Schema

### webhook_configs Table
- `id` - Primary key
- `source` - Webhook source identifier (unique)
- `secret` - Secret key for signature verification
- `signature_algorithm` - Algorithm used (sha256, sha1, sha512)
- `allowed_events` - JSON array of allowed event types
- `is_active` - Whether the configuration is active

### webhook_events Table
- `id` - Primary key
- `webhook_id` - Unique webhook identifier
- `source` - Webhook source
- `event_type` - Type of event
- `payload` - JSON payload data
- `signature` - Received signature
- `status` - Processing status
- `retry_count` - Number of retry attempts
- `next_retry_at` - Next retry timestamp
- `error_message` - Error message if failed
- `created_at` - Timestamp
- `updated_at` - Timestamp

## Security Features

- **Signature Verification**: HMAC-based signature validation
- **Timing-Safe Comparison**: Uses `hash_equals()` for signature comparison
- **SQL Injection Prevention**: Prepared statements with PDO
- **Error Handling**: No sensitive information exposed in production
- **Logging**: Detailed logs for audit and debugging

## Production Considerations

1. **Environment Variables**: Never commit `.env` file
2. **Secrets Management**: Use secure secret management (AWS Secrets Manager, etc.)
3. **Database**: Use connection pooling and proper indexing
4. **HTTPS**: Always use HTTPS in production
5. **Rate Limiting**: Add rate limiting to prevent abuse
6. **Monitoring**: Set up monitoring and alerting
7. **Backup**: Regular database backups
8. **Retry Queue**: Consider using a message queue (RabbitMQ, Redis) for retries
9. **Webhook Timeout**: Set appropriate timeout for webhook processing
10. **Idempotency**: Implement idempotency keys to prevent duplicate processing

## Cron Job for Retries

Set up a cron job to process pending retries:

```bash
# Run every 5 minutes
*/5 * * * * curl -X POST http://localhost/api/webhooks/retry/pending
```

Or use a PHP script:

```php
<?php
require_once __DIR__ . '/vendor/autoload.php';
use App\Services\WebhookProcessor;

$processor = new WebhookProcessor();
$processor->processPendingRetries();
```

## License

MIT
