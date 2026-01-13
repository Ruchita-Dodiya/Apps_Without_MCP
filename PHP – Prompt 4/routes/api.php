<?php

use App\Controllers\FeatureFlagController;
use App\Controllers\HealthController;
use App\Middleware\FeatureFlagMiddleware;

global $router;

// Health check
$router->get('/health', [HealthController::class, 'check']);

// Feature flag endpoints
$router->get('/api/features', [FeatureFlagController::class, 'index']);
$router->get('/api/features/{name}', [FeatureFlagController::class, 'show']);
$router->get('/api/features/{name}/check', [FeatureFlagController::class, 'check']);
$router->post('/api/features/{name}/enable', [FeatureFlagController::class, 'enable']);
$router->post('/api/features/{name}/disable', [FeatureFlagController::class, 'disable']);
$router->put('/api/features/{name}/rules', [FeatureFlagController::class, 'updateRules']);

// Example protected route with feature flag
$router->get('/api/protected/new-feature', function() {
    \App\Core\Response::success(['message' => 'New feature is accessible']);
}, [
    new FeatureFlagMiddleware('new_feature'),
]);
