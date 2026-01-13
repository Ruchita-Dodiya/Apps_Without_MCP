<?php

namespace App\Controllers;

use App\Core\Response;
use App\Services\FeatureFlagService;

class FeatureFlagController
{
    private FeatureFlagService $featureService;

    public function __construct()
    {
        $this->featureService = new FeatureFlagService();
    }

    /**
     * Check if a feature is enabled
     */
    public function check(array $params): void
    {
        $name = $params['name'] ?? null;
        
        if (!$name) {
            Response::error('Feature name is required', 400);
        }

        // Get context from query parameters or headers
        $context = [
            'user_id' => $_GET['user_id'] ?? $_SERVER['HTTP_X_USER_ID'] ?? null,
            'user_role' => $_GET['user_role'] ?? $_SERVER['HTTP_X_USER_ROLE'] ?? null,
            'ip' => $_SERVER['REMOTE_ADDR'] ?? null,
        ];

        $isEnabled = $this->featureService->isEnabled($name, $context);

        Response::success([
            'name' => $name,
            'enabled' => $isEnabled,
        ]);
    }

    /**
     * Get feature flag details
     */
    public function show(array $params): void
    {
        $name = $params['name'] ?? null;
        
        if (!$name) {
            Response::error('Feature name is required', 400);
        }

        $feature = $this->featureService->getFeature($name);
        
        if (!$feature) {
            Response::error('Feature flag not found', 404);
        }

        Response::success($feature);
    }

    /**
     * Get all feature flags
     */
    public function index(array $params = []): void
    {
        $features = $this->featureService->getAllFeatures();
        Response::success($features);
    }

    /**
     * Enable a feature flag
     */
    public function enable(array $params): void
    {
        $name = $params['name'] ?? null;
        
        if (!$name) {
            Response::error('Feature name is required', 400);
        }

        $data = json_decode(file_get_contents('php://input'), true);
        $description = $data['description'] ?? null;
        $rules = $data['rules'] ?? null;

        $feature = $this->featureService->enable($name, $description, $rules);
        Response::success($feature, 'Feature flag enabled');
    }

    /**
     * Disable a feature flag
     */
    public function disable(array $params): void
    {
        $name = $params['name'] ?? null;
        
        if (!$name) {
            Response::error('Feature name is required', 400);
        }

        $feature = $this->featureService->disable($name);
        Response::success($feature, 'Feature flag disabled');
    }

    /**
     * Update feature flag rules
     */
    public function updateRules(array $params): void
    {
        $name = $params['name'] ?? null;
        
        if (!$name) {
            Response::error('Feature name is required', 400);
        }

        $data = json_decode(file_get_contents('php://input'), true);
        
        if (!isset($data['rules']) || !is_array($data['rules'])) {
            Response::error('Rules array is required', 400);
        }

        $feature = $this->featureService->updateRules($name, $data['rules']);
        Response::success($feature, 'Feature flag rules updated');
    }
}
