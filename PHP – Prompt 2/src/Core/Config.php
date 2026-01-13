<?php

namespace App\Core;

class Config
{
    private static array $config = [];

    public static function load(): void
    {
        self::$config = [
            'app' => [
                'name' => $_ENV['APP_NAME'] ?? 'Payment Processor',
                'env' => $_ENV['APP_ENV'] ?? 'development',
                'timezone' => $_ENV['APP_TIMEZONE'] ?? 'UTC',
            ],
            'database' => [
                'host' => $_ENV['DB_HOST'] ?? 'localhost',
                'port' => $_ENV['DB_PORT'] ?? '3306',
                'name' => $_ENV['DB_NAME'] ?? 'payment_processor',
                'user' => $_ENV['DB_USER'] ?? 'root',
                'password' => $_ENV['DB_PASSWORD'] ?? '',
            ],
            'payment' => [
                'failure_rate' => (float) ($_ENV['PAYMENT_FAILURE_RATE'] ?? 0.1),
                'processing_delay' => (int) ($_ENV['PAYMENT_PROCESSING_DELAY'] ?? 2),
                'max_amount' => (float) ($_ENV['PAYMENT_MAX_AMOUNT'] ?? 10000),
                'min_amount' => (float) ($_ENV['PAYMENT_MIN_AMOUNT'] ?? 0.01),
            ],
            'logging' => [
                'enabled' => $_ENV['LOGGING_ENABLED'] ?? 'true',
                'file' => $_ENV['LOG_FILE'] ?? 'logs/payment_processor.log',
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
