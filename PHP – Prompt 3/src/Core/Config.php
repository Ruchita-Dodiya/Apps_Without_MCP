<?php

namespace App\Core;

class Config
{
    private static array $config = [];

    public static function load(): void
    {
        self::$config = [
            'app' => [
                'name' => $_ENV['APP_NAME'] ?? 'Webhook Verifier',
                'env' => $_ENV['APP_ENV'] ?? 'development',
                'timezone' => $_ENV['APP_TIMEZONE'] ?? 'UTC',
            ],
            'database' => [
                'host' => $_ENV['DB_HOST'] ?? 'localhost',
                'port' => $_ENV['DB_PORT'] ?? '3306',
                'name' => $_ENV['DB_NAME'] ?? 'webhook_verifier',
                'user' => $_ENV['DB_USER'] ?? 'root',
                'password' => $_ENV['DB_PASSWORD'] ?? '',
            ],
            'webhook' => [
                'max_retries' => (int) ($_ENV['WEBHOOK_MAX_RETRIES'] ?? 3),
                'retry_delay' => (int) ($_ENV['WEBHOOK_RETRY_DELAY'] ?? 60),
                'retry_backoff' => (float) ($_ENV['WEBHOOK_RETRY_BACKOFF'] ?? 2.0),
                'signature_header' => $_ENV['WEBHOOK_SIGNATURE_HEADER'] ?? 'X-Webhook-Signature',
            ],
            'logging' => [
                'enabled' => $_ENV['LOGGING_ENABLED'] ?? 'true',
                'file' => $_ENV['LOG_FILE'] ?? 'logs/webhook_verifier.log',
            ],
        ];
    }

    public static function get(string $key, $default = null)
    {
        self::load();
        $keys = explode('.', $key);
        $value = self::$config;

        foreach ($keys as $k) {
            if (!isset($value[$k])) {
                return $default;
            }
            $value = $value[$k];
        }

        return $value;
    }
}
