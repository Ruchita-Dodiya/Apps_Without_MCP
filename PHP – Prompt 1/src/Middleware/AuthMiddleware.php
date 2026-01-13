<?php

namespace App\Middleware;

use App\Core\JWT;
use App\Core\Response;

class AuthMiddleware
{
    public function handle(): bool
    {
        $token = JWT::getTokenFromHeader();

        if (!$token) {
            Response::unauthorized('Authentication token required');
            return false;
        }

        try {
            $payload = JWT::decode($token);
            $_SESSION['user_id'] = $payload['user_id'] ?? null;
            $_SESSION['user_role'] = $payload['role'] ?? null;
            return true;
        } catch (\Exception $e) {
            Response::unauthorized('Invalid or expired token');
            return false;
        }
    }
}
