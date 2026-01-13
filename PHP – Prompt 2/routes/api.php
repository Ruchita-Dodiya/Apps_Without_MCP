<?php

use App\Controllers\PaymentController;
use App\Controllers\HealthController;
use App\Middleware\ValidationMiddleware;

global $router;

// Health check
$router->get('/health', [HealthController::class, 'check']);

// Payment processing
$router->post('/api/payments/process', [PaymentController::class, 'process'], [
    new ValidationMiddleware([
        'merchant_id' => ['required', 'min_length:3'],
        'amount' => ['required', 'numeric', 'min:0.01', 'max:10000'],
        'currency' => ['required', 'min_length:3', 'max_length:3'],
        'card_number' => ['required', 'min_length:13', 'max_length:19'],
        'card_holder' => ['required', 'min_length:2'],
    ]),
]);

// Get transaction status
$router->get('/api/payments/status/{transaction_id}', [PaymentController::class, 'status']);

// List transactions
$router->get('/api/payments', [PaymentController::class, 'list']);

// Get transaction by ID
$router->get('/api/payments/{id}', [PaymentController::class, 'show']);
