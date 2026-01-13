<?php

namespace App\Controllers;

use App\Core\Response;
use App\Core\JWT;
use App\Models\User;

class AuthController
{
    private User $userModel;

    public function __construct()
    {
        $this->userModel = new User();
    }

    public function login(array $params = []): void
    {
        $data = json_decode(file_get_contents('php://input'), true);
        
        if (!isset($data['email']) || !isset($data['password'])) {
            Response::error('Email and password are required', 422);
        }

        $user = $this->userModel->findByEmail($data['email']);

        if (!$user || !$this->userModel->verifyPassword($data['password'], $user['password'])) {
            Response::error('Invalid credentials', 401);
        }

        $token = JWT::encode([
            'user_id' => $user['id'],
            'email' => $user['email'],
            'role' => $user['role_name'] ?? 'user',
        ]);

        Response::success([
            'token' => $token,
            'user' => [
                'id' => $user['id'],
                'username' => $user['username'],
                'email' => $user['email'],
                'role' => $user['role_name'] ?? null,
            ],
        ], 'Login successful');
    }

    public function register(array $params = []): void
    {
        $data = json_decode(file_get_contents('php://input'), true);
        
        if (!isset($data['username']) || !isset($data['email']) || !isset($data['password'])) {
            Response::error('Username, email, and password are required', 422);
        }

        // Check if user already exists
        if ($this->userModel->findByEmail($data['email'])) {
            Response::error('User with this email already exists', 409);
        }

        $user = $this->userModel->create($data);

        unset($user['password']);

        Response::success($user, 'User registered successfully', 201);
    }
}
