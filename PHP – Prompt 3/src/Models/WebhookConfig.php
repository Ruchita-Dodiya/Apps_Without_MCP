<?php

namespace App\Models;

use App\Core\Database;

class WebhookConfig
{
    private \PDO $db;

    public function __construct()
    {
        $this->db = Database::getInstance();
    }

    public function findBySource(string $source): ?array
    {
        $sql = "SELECT * FROM webhook_configs WHERE source = :source AND is_active = 1";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['source' => $source]);
        $config = $stmt->fetch();
        
        if ($config && $config['allowed_events']) {
            $config['allowed_events'] = json_decode($config['allowed_events'], true);
        }
        
        return $config ?: null;
    }

    public function findAll(): array
    {
        $sql = "SELECT * FROM webhook_configs WHERE is_active = 1";
        $stmt = $this->db->query($sql);
        $configs = $stmt->fetchAll();
        
        foreach ($configs as &$config) {
            if ($config['allowed_events']) {
                $config['allowed_events'] = json_decode($config['allowed_events'], true);
            }
        }
        
        return $configs;
    }
}
