# PHP Payment Processor Service

A production-ready PHP backend service that simulates payment processing with comprehensive request validation, transaction state management, failure scenario handling, and detailed logging.

## Features

- **Payment Processing**: Simulate payment transactions with configurable failure rates
- **Transaction States**: Track transactions through states (pending, processing, completed, failed, cancelled)
- **Request Validation**: Comprehensive input validation for payment requests
- **Failure Scenarios**: Simulate various failure scenarios (insufficient funds, card declined, expired card, etc.)
- **Transaction Logging**: Detailed logging of all payment processing activities
- **Transaction History**: Query transaction status and history
- **Card Validation**: Luhn algorithm validation for card numbers
- **Amount Limits**: Configurable minimum and maximum payment amounts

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
│   │   ├── PaymentController.php # Payment endpoints
│   │   └── HealthController.php  # Health check
│   ├── Models/                 # Data models
│   │   └── Transaction.php     # Transaction model
│   ├── Services/               # Business logic
│   │   └── PaymentProcessor.php # Payment processing service
│   └── Middleware/             # Middleware classes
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
   Edit `.env` with your database credentials and payment settings.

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
APP_NAME=Payment Processor
APP_ENV=development
APP_TIMEZONE=UTC

DB_HOST=localhost
DB_PORT=3306
DB_NAME=payment_processor
DB_USER=root
DB_PASSWORD=your_password

# Payment Processing Configuration
PAYMENT_FAILURE_RATE=0.1          # 10% failure rate (0.0 to 1.0)
PAYMENT_PROCESSING_DELAY=2         # Processing delay in seconds
PAYMENT_MAX_AMOUNT=10000           # Maximum payment amount
PAYMENT_MIN_AMOUNT=0.01           # Minimum payment amount

# Logging Configuration
LOGGING_ENABLED=true
LOG_FILE=logs/payment_processor.log
```

## API Endpoints

### Process Payment

```http
POST /api/payments/process
Content-Type: application/json

{
  "merchant_id": "MERCHANT123",
  "amount": 100.50,
  "currency": "USD",
  "card_number": "4111111111111111",
  "card_holder": "John Doe"
}
```

**Success Response** (200 OK):
```json
{
  "success": true,
  "message": "Payment processed successfully",
  "data": {
    "transaction_id": "TXN202401011200001234",
    "status": "completed",
    "amount": 100.50,
    "currency": "USD"
  }
}
```

**Failure Response** (402 Payment Required):
```json
{
  "success": false,
  "error": "insufficient_funds",
  "errors": {
    "transaction_id": "TXN202401011200001234",
    "status": "failed"
  }
}
```

### Get Transaction Status

```http
GET /api/payments/status/{transaction_id}
```

**Response** (200 OK):
```json
{
  "success": true,
  "data": {
    "transaction_id": "TXN202401011200001234",
    "status": "completed",
    "amount": 100.50,
    "currency": "USD",
    "failure_reason": null,
    "created_at": "2024-01-01 12:00:00",
    "updated_at": "2024-01-01 12:00:02"
  }
}
```

### List Transactions

```http
GET /api/payments?limit=50&offset=0&status=completed
```

**Query Parameters**:
- `limit`: Number of records to return (default: 50)
- `offset`: Number of records to skip (default: 0)
- `status`: Filter by status (pending, processing, completed, failed, cancelled)

### Get Transaction by ID

```http
GET /api/payments/{id}
```

### Health Check

```http
GET /health
```

## Usage Examples

### Process a Payment

```bash
curl -X POST http://localhost/api/payments/process \
  -H "Content-Type: application/json" \
  -d '{
    "merchant_id": "MERCHANT123",
    "amount": 100.50,
    "currency": "USD",
    "card_number": "4111111111111111",
    "card_holder": "John Doe"
  }'
```

### Check Transaction Status

```bash
curl http://localhost/api/payments/status/TXN202401011200001234
```

### List All Transactions

```bash
curl http://localhost/api/payments
```

### List Failed Transactions

```bash
curl "http://localhost/api/payments?status=failed"
```

## Transaction States

1. **pending**: Transaction created, waiting to be processed
2. **processing**: Transaction is currently being processed
3. **completed**: Transaction processed successfully
4. **failed**: Transaction failed (see failure_reason)
5. **cancelled**: Transaction was cancelled

## Failure Scenarios

The service simulates various failure scenarios:

- **insufficient_funds**: Account has insufficient funds
- **card_declined**: Card was declined by issuer
- **expired_card**: Card has expired
- **invalid_card_number**: Card number failed validation (Luhn algorithm)
- **amount_below_minimum**: Payment amount is below minimum
- **amount_exceeds_maximum**: Payment amount exceeds maximum
- **network_error**: Network communication error

### Failure Rate Configuration

The failure rate is configurable via `PAYMENT_FAILURE_RATE` in `.env`:
- `0.0` = 0% failure rate (all payments succeed)
- `0.1` = 10% failure rate
- `0.5` = 50% failure rate
- `1.0` = 100% failure rate (all payments fail)

## Validation Rules

### Payment Request
- `merchant_id`: Required, minimum 3 characters
- `amount`: Required, numeric, between 0.01 and 10000
- `currency`: Required, 3 characters (ISO currency code)
- `card_number`: Required, 13-19 characters, valid Luhn algorithm
- `card_holder`: Required, minimum 2 characters

## Card Number Validation

The service uses the Luhn algorithm to validate card numbers. Test card numbers:

- **Valid**: `4111111111111111` (Visa test card)
- **Valid**: `5555555555554444` (Mastercard test card)
- **Invalid**: `1234567890123456` (fails Luhn check)

## Logging

All payment processing activities are logged to `logs/payment_processor.log`:

```
[2024-01-01 12:00:00] [INFO] Payment processing started {"transaction_id":"TXN202401011200001234","merchant_id":"MERCHANT123","amount":100.5}
[2024-01-01 12:00:02] [INFO] Payment processing completed {"transaction_id":"TXN202401011200001234","status":"completed"}
```

Or for failures:

```
[2024-01-01 12:00:00] [INFO] Payment processing started {"transaction_id":"TXN202401011200001234","merchant_id":"MERCHANT123","amount":100.5}
[2024-01-01 12:00:02] [ERROR] Payment processing failed {"transaction_id":"TXN202401011200001234","reason":"insufficient_funds"}
```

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
- `400` - Bad Request
- `402` - Payment Required (payment failed)
- `404` - Not Found
- `422` - Validation Error
- `500` - Internal Server Error

## Database Schema

### Transactions Table
- `id` - Primary key
- `transaction_id` - Unique transaction identifier
- `merchant_id` - Merchant identifier
- `amount` - Payment amount
- `currency` - Currency code (USD, EUR, etc.)
- `payment_method` - Payment method (card, etc.)
- `card_number` - Masked card number
- `card_holder` - Card holder name
- `status` - Transaction status
- `failure_reason` - Reason for failure (if failed)
- `created_at` - Timestamp
- `updated_at` - Timestamp

## Security Features

- **Card Number Masking**: Card numbers are masked in database (only last 4 digits stored)
- **Input Validation**: Comprehensive validation prevents invalid data
- **SQL Injection Prevention**: Prepared statements with PDO
- **Error Handling**: No sensitive information exposed in production
- **Logging**: Detailed logs for audit and debugging

## Production Considerations

1. **Environment Variables**: Never commit `.env` file
2. **Database**: Use connection pooling and proper indexing
3. **HTTPS**: Always use HTTPS in production
4. **Rate Limiting**: Add rate limiting to prevent abuse
5. **Monitoring**: Set up monitoring and alerting
6. **Backup**: Regular database backups
7. **PCI Compliance**: For real payments, ensure PCI DSS compliance
8. **Encryption**: Encrypt sensitive data at rest
9. **API Keys**: Add API key authentication
10. **Webhooks**: Implement webhook notifications for payment status changes

## Testing Failure Scenarios

To test different failure scenarios:

1. **Random Failures**: Set `PAYMENT_FAILURE_RATE` to desired percentage
2. **Expired Card**: Use card numbers ending in 0 or 1
3. **Invalid Card**: Use card numbers that fail Luhn validation
4. **Amount Limits**: Try amounts below minimum or above maximum

## License

MIT
