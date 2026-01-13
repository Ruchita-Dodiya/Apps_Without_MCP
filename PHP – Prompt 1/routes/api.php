<?php

use App\Controllers\AuthController;
use App\Controllers\UserController;
use App\Controllers\RoleController;
use App\Middleware\AuthMiddleware;
use App\Middleware\RoleMiddleware;
use App\Middleware\ValidationMiddleware;

global $router;

// Auth routes (public)
$router->post('/api/auth/register', [AuthController::class, 'register'], [
    new ValidationMiddleware([
        'username' => ['required', 'min:3', 'max:50'],
        'email' => ['required', 'email'],
        'password' => ['required', 'min:6'],
    ]),
]);

$router->post('/api/auth/login', [AuthController::class, 'login'], [
    new ValidationMiddleware([
        'email' => ['required', 'email'],
        'password' => ['required'],
    ]),
]);

// User routes (protected)
$router->get('/api/users', [UserController::class, 'index'], [
    new AuthMiddleware(),
]);

$router->get('/api/users/{id}', [UserController::class, 'show'], [
    new AuthMiddleware(),
]);

$router->post('/api/users', [UserController::class, 'create'], [
    new AuthMiddleware(),
    new RoleMiddleware(['admin']),
    new ValidationMiddleware([
        'username' => ['required', 'min:3', 'max:50'],
        'email' => ['required', 'email'],
        'password' => ['required', 'min:6'],
    ]),
]);

$router->put('/api/users/{id}', [UserController::class, 'update'], [
    new AuthMiddleware(),
    new RoleMiddleware(['admin']),
]);

$router->delete('/api/users/{id}', [UserController::class, 'delete'], [
    new AuthMiddleware(),
    new RoleMiddleware(['admin']),
]);

// Role routes (protected, admin only)
$router->get('/api/roles', [RoleController::class, 'index'], [
    new AuthMiddleware(),
]);

$router->get('/api/roles/{id}', [RoleController::class, 'show'], [
    new AuthMiddleware(),
]);

$router->post('/api/roles', [RoleController::class, 'create'], [
    new AuthMiddleware(),
    new RoleMiddleware(['admin']),
    new ValidationMiddleware([
        'name' => ['required', 'min:2', 'max:50'],
    ]),
]);

$router->put('/api/roles/{id}', [RoleController::class, 'update'], [
    new AuthMiddleware(),
    new RoleMiddleware(['admin']),
]);

$router->delete('/api/roles/{id}', [RoleController::class, 'delete'], [
    new AuthMiddleware(),
    new RoleMiddleware(['admin']),
]);
