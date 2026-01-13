<?php

namespace App\Middleware;

use App\Core\Response;
use App\Services\FeatureFlagService;

class FeatureFlagMiddleware
{
    private string $featureName;
    private array $context;

    public function __construct(string $featureName, array $context = [])
    {
        $this->featureName = $featureName;
        $this->context = $context;
    }

    public function handle(): bool
    {
        $featureService = new FeatureFlagService();
        
        // Build context from request
        $context = array_merge($this->context, [
            'user_id' => $_GET['user_id'] ?? $_SERVER['HTTP_X_USER_ID'] ?? null,
            'user_role' => $_GET['user_role'] ?? $_SERVER['HTTP_X_USER_ROLE'] ?? null,
            'ip' => $_SERVER['REMOTE_ADDR'] ?? null,
        ]);

        if (!$featureService->isEnabled($this->featureName, $context)) {
            Response::error('Feature not enabled', 403);
            return false;
        }

        return true;
    }
}
