<?php

use App\Controllers\WebhookController;
use App\Controllers\HealthController;

global $router;

// Health check
$router->get('/health', [HealthController::class, 'check']);

// Webhook endpoints
$router->post('/api/webhooks/{source}', [WebhookController::class, 'receive']);

// Webhook management
$router->get('/api/webhooks', [WebhookController::class, 'list']);
$router->get('/api/webhooks/{id}', [WebhookController::class, 'show']);
$router->post('/api/webhooks/{id}/retry', [WebhookController::class, 'retry']);
$router->post('/api/webhooks/retry/pending', [WebhookController::class, 'processRetries']);
