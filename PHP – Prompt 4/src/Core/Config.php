<?php

namespace App\Core;

class Config
{
    private static array $config = [];

    public static function load(): void
    {
        self::$config = [
            'app' => [
                'name' => $_ENV['APP_NAME'] ?? 'Feature Flags API',
                'env' => $_ENV['APP_ENV'] ?? 'development',
                'timezone' => $_ENV['APP_TIMEZONE'] ?? 'UTC',
            ],
            'database' => [
                'host' => $_ENV['DB_HOST'] ?? 'localhost',
                'port' => $_ENV['DB_PORT'] ?? '3306',
                'name' => $_ENV['DB_NAME'] ?? 'feature_flags',
                'user' => $_ENV['DB_USER'] ?? 'root',
                'password' => $_ENV['DB_PASSWORD'] ?? '',
            ],
            'features' => [
                'config_file' => $_ENV['FEATURES_CONFIG_FILE'] ?? 'config/features.json',
                'cache_enabled' => $_ENV['FEATURES_CACHE_ENABLED'] ?? 'true',
                'cache_ttl' => (int) ($_ENV['FEATURES_CACHE_TTL'] ?? 300),
            ],
            'logging' => [
                'enabled' => $_ENV['LOGGING_ENABLED'] ?? 'true',
                'file' => $_ENV['LOG_FILE'] ?? 'logs/feature_flags.log',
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
