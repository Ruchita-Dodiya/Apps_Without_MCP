<?php

require_once __DIR__ . '/vendor/autoload.php';

use App\Core\Router;
use App\Core\Config;
use App\Core\ErrorHandler;

// Load environment variables
$dotenv = Dotenv\Dotenv::createImmutable(__DIR__);
$dotenv->load();

// Set error reporting
error_reporting(E_ALL);
ini_set('display_errors', '0');

// Set timezone
date_default_timezone_set(Config::get('app.timezone', 'UTC'));

// Set headers
header('Content-Type: application/json; charset=UTF-8');
header('Access-Control-Allow-Origin: *');
header('Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS');
header('Access-Control-Allow-Headers: Content-Type, Authorization');

// Handle preflight requests
if ($_SERVER['REQUEST_METHOD'] === 'OPTIONS') {
    http_response_code(200);
    exit;
}

// Initialize error handler
ErrorHandler::register();

// Start session for middleware
if (session_status() === PHP_SESSION_NONE) {
    session_start();
}

// Initialize router
$router = new Router();

// Load routes (pass router to routes file)
require_once __DIR__ . '/routes/api.php';

// Dispatch request
try {
    $router->dispatch();
} catch (Exception $e) {
    ErrorHandler::handleException($e);
}
