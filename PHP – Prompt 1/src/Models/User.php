<?php

namespace App\Models;

use App\Core\Database;

class User
{
    private \PDO $db;

    public function __construct()
    {
        $this->db = Database::getInstance();
    }

    public function create(array $data): array
    {
        $sql = "INSERT INTO users (username, email, password, role_id, created_at) 
                VALUES (:username, :email, :password, :role_id, NOW())";
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute([
            'username' => $data['username'],
            'email' => $data['email'],
            'password' => password_hash($data['password'], PASSWORD_DEFAULT),
            'role_id' => $data['role_id'] ?? null,
        ]);

        return $this->findById($this->db->lastInsertId());
    }

    public function findById(int $id): ?array
    {
        $sql = "SELECT u.*, r.name as role_name, r.permissions 
                FROM users u 
                LEFT JOIN roles r ON u.role_id = r.id 
                WHERE u.id = :id";
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['id' => $id]);
        
        $user = $stmt->fetch();
        
        if ($user && $user['permissions']) {
            $user['permissions'] = json_decode($user['permissions'], true);
        }
        
        return $user ?: null;
    }

    public function findByEmail(string $email): ?array
    {
        $sql = "SELECT u.*, r.name as role_name, r.permissions 
                FROM users u 
                LEFT JOIN roles r ON u.role_id = r.id 
                WHERE u.email = :email";
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['email' => $email]);
        
        $user = $stmt->fetch();
        
        if ($user && $user['permissions']) {
            $user['permissions'] = json_decode($user['permissions'], true);
        }
        
        return $user ?: null;
    }

    public function findAll(int $limit = 50, int $offset = 0): array
    {
        $sql = "SELECT u.*, r.name as role_name 
                FROM users u 
                LEFT JOIN roles r ON u.role_id = r.id 
                ORDER BY u.created_at DESC 
                LIMIT :limit OFFSET :offset";
        
        $stmt = $this->db->prepare($sql);
        $stmt->bindValue(':limit', $limit, \PDO::PARAM_INT);
        $stmt->bindValue(':offset', $offset, \PDO::PARAM_INT);
        $stmt->execute();
        
        return $stmt->fetchAll();
    }

    public function update(int $id, array $data): ?array
    {
        $allowedFields = ['username', 'email', 'role_id'];
        $updates = [];

        foreach ($allowedFields as $field) {
            if (isset($data[$field])) {
                $updates[] = "{$field} = :{$field}";
            }
        }

        if (isset($data['password'])) {
            $updates[] = "password = :password";
            $data['password'] = password_hash($data['password'], PASSWORD_DEFAULT);
        }

        if (empty($updates)) {
            return $this->findById($id);
        }

        $sql = "UPDATE users SET " . implode(', ', $updates) . ", updated_at = NOW() WHERE id = :id";
        $data['id'] = $id;
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute($data);

        return $this->findById($id);
    }

    public function delete(int $id): bool
    {
        $sql = "DELETE FROM users WHERE id = :id";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['id' => $id]);
        
        return $stmt->rowCount() > 0;
    }

    public function verifyPassword(string $password, string $hash): bool
    {
        return password_verify($password, $hash);
    }
}
