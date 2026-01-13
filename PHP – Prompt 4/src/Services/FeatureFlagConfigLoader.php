<?php

namespace App\Services;

use App\Core\Config;
use App\Core\Logger;

class FeatureFlagConfigLoader
{
    private Logger $logger;
    private ?array $cache = null;
    private int $cacheTime = 0;

    public function __construct()
    {
        $this->logger = Logger::getInstance();
    }

    /**
     * Load feature flags from configuration file
     */
    public function load(): array
    {
        $cacheEnabled = Config::get('features.cache_enabled', 'true') === 'true';
        $cacheTtl = Config::get('features.cache_ttl', 300);

        // Check cache
        if ($cacheEnabled && $this->cache !== null && (time() - $this->cacheTime) < $cacheTtl) {
            return $this->cache;
        }

        $configFile = Config::get('features.config_file', 'config/features.json');
        $fullPath = __DIR__ . '/../../' . $configFile;

        if (!file_exists($fullPath)) {
            $this->logger->warning('Feature flag config file not found', ['file' => $fullPath]);
            return [];
        }

        $content = file_get_contents($fullPath);
        $config = json_decode($content, true);

        if (json_last_error() !== JSON_ERROR_NONE) {
            $this->logger->error('Invalid JSON in feature flag config file', [
                'file' => $fullPath,
                'error' => json_last_error_msg(),
            ]);
            return [];
        }

        // Cache the result
        if ($cacheEnabled) {
            $this->cache = $config;
            $this->cacheTime = time();
        }

        $this->logger->debug('Feature flags loaded from config file', [
            'file' => $fullPath,
            'count' => count($config),
        ]);

        return $config;
    }

    /**
     * Clear cache
     */
    public function clearCache(): void
    {
        $this->cache = null;
        $this->cacheTime = 0;
    }

    /**
     * Get feature flag from config file
     */
    public function getFeature(string $name): ?array
    {
        $config = $this->load();
        return $config[$name] ?? null;
    }
}
