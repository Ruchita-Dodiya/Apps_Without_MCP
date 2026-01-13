<?php

namespace App\Models;

use App\Core\Database;

class FeatureFlag
{
    private \PDO $db;

    public function __construct()
    {
        $this->db = Database::getInstance();
    }

    public function create(array $data): array
    {
        $sql = "INSERT INTO feature_flags 
                (name, is_enabled, description, access_rules, created_at) 
                VALUES 
                (:name, :is_enabled, :description, :access_rules, NOW())";
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute([
            'name' => $data['name'],
            'is_enabled' => $data['is_enabled'] ?? false,
            'description' => $data['description'] ?? '',
            'access_rules' => isset($data['access_rules']) ? json_encode($data['access_rules']) : null,
        ]);

        return $this->findById($this->db->lastInsertId());
    }

    public function findById(int $id): ?array
    {
        $sql = "SELECT * FROM feature_flags WHERE id = :id";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['id' => $id]);
        return $stmt->fetch() ?: null;
    }

    public function findByName(string $name): ?array
    {
        $sql = "SELECT * FROM feature_flags WHERE name = :name";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['name' => $name]);
        return $stmt->fetch() ?: null;
    }

    public function findAll(): array
    {
        $sql = "SELECT * FROM feature_flags ORDER BY created_at DESC";
        $stmt = $this->db->query($sql);
        return $stmt->fetchAll();
    }

    public function update(int $id, array $data): bool
    {
        $updates = [];
        $params = ['id' => $id];

        if (isset($data['is_enabled'])) {
            $updates[] = "is_enabled = :is_enabled";
            $params['is_enabled'] = $data['is_enabled'];
        }

        if (isset($data['description'])) {
            $updates[] = "description = :description";
            $params['description'] = $data['description'];
        }

        if (isset($data['access_rules'])) {
            $updates[] = "access_rules = :access_rules";
            $params['access_rules'] = json_encode($data['access_rules']);
        }

        if (empty($updates)) {
            return false;
        }

        $sql = "UPDATE feature_flags SET " . implode(', ', $updates) . ", updated_at = NOW() WHERE id = :id";
        $stmt = $this->db->prepare($sql);
        return $stmt->execute($params);
    }

    public function delete(int $id): bool
    {
        $sql = "DELETE FROM feature_flags WHERE id = :id";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['id' => $id]);
        return $stmt->rowCount() > 0;
    }
}
