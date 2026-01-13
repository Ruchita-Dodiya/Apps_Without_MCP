<?php

namespace App\Controllers;

use App\Core\Response;
use App\Models\Role;

class RoleController
{
    private Role $roleModel;

    public function __construct()
    {
        $this->roleModel = new Role();
    }

    public function index(array $params = []): void
    {
        $roles = $this->roleModel->findAll();
        Response::success($roles);
    }

    public function show(array $params): void
    {
        $id = (int) $params['id'];
        $role = $this->roleModel->findById($id);

        if (!$role) {
            Response::notFound('Role not found');
        }

        Response::success($role);
    }

    public function create(array $params = []): void
    {
        $data = json_decode(file_get_contents('php://input'), true);
        
        if (!isset($data['name'])) {
            Response::error('Role name is required', 422);
        }

        $role = $this->roleModel->create($data);
        Response::success($role, 'Role created successfully', 201);
    }

    public function update(array $params): void
    {
        $id = (int) $params['id'];
        
        if (!$this->roleModel->findById($id)) {
            Response::notFound('Role not found');
        }

        $data = json_decode(file_get_contents('php://input'), true);
        $role = $this->roleModel->update($id, $data);

        if (!$role) {
            Response::error('Failed to update role', 500);
        }

        Response::success($role, 'Role updated successfully');
    }

    public function delete(array $params): void
    {
        $id = (int) $params['id'];
        
        if (!$this->roleModel->findById($id)) {
            Response::notFound('Role not found');
        }

        if ($this->roleModel->delete($id)) {
            Response::success(null, 'Role deleted successfully');
        } else {
            Response::error('Failed to delete role', 500);
        }
    }
}
