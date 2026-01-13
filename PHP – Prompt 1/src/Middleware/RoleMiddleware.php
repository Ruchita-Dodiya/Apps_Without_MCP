<?php

namespace App\Middleware;

use App\Core\Response;

class RoleMiddleware
{
    private array $allowedRoles;

    public function __construct(array $allowedRoles)
    {
        $this->allowedRoles = $allowedRoles;
    }

    public function handle(): bool
    {
        $userRole = $_SESSION['user_role'] ?? null;

        if (!$userRole || !in_array($userRole, $this->allowedRoles)) {
            Response::forbidden('Insufficient permissions');
            return false;
        }

        return true;
    }
}
