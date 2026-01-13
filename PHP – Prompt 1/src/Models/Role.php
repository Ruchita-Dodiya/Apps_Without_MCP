<?php

namespace App\Models;

use App\Core\Database;

class Role
{
    private \PDO $db;

    public function __construct()
    {
        $this->db = Database::getInstance();
    }

    public function create(array $data): array
    {
        $sql = "INSERT INTO roles (name, permissions, created_at) 
                VALUES (:name, :permissions, NOW())";
        
        $permissions = isset($data['permissions']) 
            ? json_encode($data['permissions']) 
            : json_encode([]);
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute([
            'name' => $data['name'],
            'permissions' => $permissions,
        ]);

        return $this->findById($this->db->lastInsertId());
    }

    public function findById(int $id): ?array
    {
        $sql = "SELECT * FROM roles WHERE id = :id";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['id' => $id]);
        
        $role = $stmt->fetch();
        
        if ($role && $role['permissions']) {
            $role['permissions'] = json_decode($role['permissions'], true);
        }
        
        return $role ?: null;
    }

    public function findAll(): array
    {
        $sql = "SELECT * FROM roles ORDER BY created_at DESC";
        $stmt = $this->db->query($sql);
        
        $roles = $stmt->fetchAll();
        
        foreach ($roles as &$role) {
            if ($role['permissions']) {
                $role['permissions'] = json_decode($role['permissions'], true);
            }
        }
        
        return $roles;
    }

    public function update(int $id, array $data): ?array
    {
        $updates = [];
        
        if (isset($data['name'])) {
            $updates[] = "name = :name";
        }
        
        if (isset($data['permissions'])) {
            $updates[] = "permissions = :permissions";
            $data['permissions'] = json_encode($data['permissions']);
        }

        if (empty($updates)) {
            return $this->findById($id);
        }

        $sql = "UPDATE roles SET " . implode(', ', $updates) . ", updated_at = NOW() WHERE id = :id";
        $data['id'] = $id;
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute($data);

        return $this->findById($id);
    }

    public function delete(int $id): bool
    {
        $sql = "DELETE FROM roles WHERE id = :id";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['id' => $id]);
        
        return $stmt->rowCount() > 0;
    }
}
