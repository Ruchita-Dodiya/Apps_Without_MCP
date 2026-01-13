<?php

namespace App\Services;

use App\Core\Logger;
use App\Models\FeatureFlag;
use App\Services\FeatureFlagConfigLoader;
use App\Services\AccessRuleValidator;

class FeatureFlagService
{
    private FeatureFlag $featureFlagModel;
    private FeatureFlagConfigLoader $configLoader;
    private AccessRuleValidator $ruleValidator;
    private Logger $logger;

    public function __construct()
    {
        $this->featureFlagModel = new FeatureFlag();
        $this->configLoader = new FeatureFlagConfigLoader();
        $this->ruleValidator = new AccessRuleValidator();
        $this->logger = Logger::getInstance();
    }

    /**
     * Check if a feature is enabled
     */
    public function isEnabled(string $name, array $context = []): bool
    {
        // First check database (runtime override)
        $dbFlag = $this->featureFlagModel->findByName($name);
        
        if ($dbFlag !== null) {
            // Database takes precedence
            if (!$dbFlag['is_enabled']) {
                return false;
            }

            // Validate access rules from database
            $rules = $dbFlag['access_rules'] ? json_decode($dbFlag['access_rules'], true) : [];
            return $this->ruleValidator->validate($rules, array_merge($context, ['feature_name' => $name]));
        }

        // Fall back to config file
        $configFlag = $this->configLoader->getFeature($name);
        
        if ($configFlag === null) {
            $this->logger->debug('Feature flag not found', ['name' => $name]);
            return false;
        }

        // Check if enabled in config
        if (!($configFlag['enabled'] ?? false)) {
            return false;
        }

        // Validate access rules from config
        $rules = $configFlag['rules'] ?? [];
        return $this->ruleValidator->validate($rules, array_merge($context, ['feature_name' => $name]));
    }

    /**
     * Get feature flag details
     */
    public function getFeature(string $name): ?array
    {
        // Check database first
        $dbFlag = $this->featureFlagModel->findByName($name);
        
        if ($dbFlag !== null) {
            return [
                'name' => $dbFlag['name'],
                'enabled' => (bool) $dbFlag['is_enabled'],
                'description' => $dbFlag['description'],
                'rules' => $dbFlag['access_rules'] ? json_decode($dbFlag['access_rules'], true) : [],
                'source' => 'database',
            ];
        }

        // Fall back to config file
        $configFlag = $this->configLoader->getFeature($name);
        
        if ($configFlag === null) {
            return null;
        }

        return [
            'name' => $name,
            'enabled' => $configFlag['enabled'] ?? false,
            'description' => $configFlag['description'] ?? '',
            'rules' => $configFlag['rules'] ?? [],
            'source' => 'config',
        ];
    }

    /**
     * Enable a feature flag
     */
    public function enable(string $name, ?string $description = null, ?array $rules = null): array
    {
        $existing = $this->featureFlagModel->findByName($name);

        if ($existing) {
            $this->featureFlagModel->update($existing['id'], [
                'is_enabled' => true,
                'description' => $description ?? $existing['description'],
                'access_rules' => $rules ?? ($existing['access_rules'] ? json_decode($existing['access_rules'], true) : []),
            ]);
        } else {
            $this->featureFlagModel->create([
                'name' => $name,
                'is_enabled' => true,
                'description' => $description ?? '',
                'access_rules' => $rules ?? [],
            ]);
        }

        $this->logger->info('Feature flag enabled', ['name' => $name]);

        return $this->getFeature($name);
    }

    /**
     * Disable a feature flag
     */
    public function disable(string $name): array
    {
        $existing = $this->featureFlagModel->findByName($name);

        if ($existing) {
            $this->featureFlagModel->update($existing['id'], ['is_enabled' => false]);
        } else {
            // Create disabled flag in database
            $this->featureFlagModel->create([
                'name' => $name,
                'is_enabled' => false,
                'description' => '',
                'access_rules' => [],
            ]);
        }

        $this->logger->info('Feature flag disabled', ['name' => $name]);

        return $this->getFeature($name);
    }

    /**
     * Update feature flag rules
     */
    public function updateRules(string $name, array $rules): array
    {
        $existing = $this->featureFlagModel->findByName($name);

        if ($existing) {
            $this->featureFlagModel->update($existing['id'], ['access_rules' => $rules]);
        } else {
            $this->featureFlagModel->create([
                'name' => $name,
                'is_enabled' => true,
                'description' => '',
                'access_rules' => $rules,
            ]);
        }

        $this->logger->info('Feature flag rules updated', ['name' => $name]);

        return $this->getFeature($name);
    }

    /**
     * Get all feature flags
     */
    public function getAllFeatures(): array
    {
        // Get from database
        $dbFlags = $this->featureFlagModel->findAll();
        $features = [];

        foreach ($dbFlags as $flag) {
            $features[$flag['name']] = [
                'name' => $flag['name'],
                'enabled' => (bool) $flag['is_enabled'],
                'description' => $flag['description'],
                'rules' => $flag['access_rules'] ? json_decode($flag['access_rules'], true) : [],
                'source' => 'database',
            ];
        }

        // Merge with config file flags
        $configFlags = $this->configLoader->load();
        
        foreach ($configFlags as $name => $config) {
            if (!isset($features[$name])) {
                $features[$name] = [
                    'name' => $name,
                    'enabled' => $config['enabled'] ?? false,
                    'description' => $config['description'] ?? '',
                    'rules' => $config['rules'] ?? [],
                    'source' => 'config',
                ];
            }
        }

        return array_values($features);
    }
}
