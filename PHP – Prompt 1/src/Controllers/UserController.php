<?php

namespace App\Controllers;

use App\Core\Response;
use App\Models\User;

class UserController
{
    private User $userModel;

    public function __construct()
    {
        $this->userModel = new User();
    }

    public function index(array $params = []): void
    {
        $limit = isset($_GET['limit']) ? (int) $_GET['limit'] : 50;
        $offset = isset($_GET['offset']) ? (int) $_GET['offset'] : 0;

        $users = $this->userModel->findAll($limit, $offset);
        
        // Remove passwords from response
        foreach ($users as &$user) {
            unset($user['password']);
        }

        Response::success($users);
    }

    public function show(array $params): void
    {
        $id = (int) $params['id'];
        $user = $this->userModel->findById($id);

        if (!$user) {
            Response::notFound('User not found');
        }

        unset($user['password']);
        Response::success($user);
    }

    public function create(array $params = []): void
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

        Response::success($user, 'User created successfully', 201);
    }

    public function update(array $params): void
    {
        $id = (int) $params['id'];
        
        if (!$this->userModel->findById($id)) {
            Response::notFound('User not found');
        }

        $data = json_decode(file_get_contents('php://input'), true);
        $user = $this->userModel->update($id, $data);

        if (!$user) {
            Response::error('Failed to update user', 500);
        }

        unset($user['password']);
        Response::success($user, 'User updated successfully');
    }

    public function delete(array $params): void
    {
        $id = (int) $params['id'];
        
        if (!$this->userModel->findById($id)) {
            Response::notFound('User not found');
        }

        if ($this->userModel->delete($id)) {
            Response::success(null, 'User deleted successfully');
        } else {
            Response::error('Failed to delete user', 500);
        }
    }
}
