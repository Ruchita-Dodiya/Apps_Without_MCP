<?php

namespace App\Models;

use App\Core\Database;

class WebhookEvent
{
    private \PDO $db;

    public function __construct()
    {
        $this->db = Database::getInstance();
    }

    public function create(array $data): array
    {
        $sql = "INSERT INTO webhook_events 
                (webhook_id, source, event_type, payload, signature, 
                 status, retry_count, next_retry_at, created_at) 
                VALUES 
                (:webhook_id, :source, :event_type, :payload, :signature, 
                 :status, :retry_count, :next_retry_at, NOW())";
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute([
            'webhook_id' => $data['webhook_id'],
            'source' => $data['source'],
            'event_type' => $data['event_type'],
            'payload' => json_encode($data['payload']),
            'signature' => $data['signature'] ?? null,
            'status' => $data['status'] ?? 'pending',
            'retry_count' => $data['retry_count'] ?? 0,
            'next_retry_at' => $data['next_retry_at'] ?? null,
        ]);

        return $this->findById($this->db->lastInsertId());
    }

    public function findById(int $id): ?array
    {
        $sql = "SELECT * FROM webhook_events WHERE id = :id";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['id' => $id]);
        $event = $stmt->fetch();
        
        if ($event && $event['payload']) {
            $event['payload'] = json_decode($event['payload'], true);
        }
        
        return $event ?: null;
    }

    public function findByWebhookId(string $webhookId): ?array
    {
        $sql = "SELECT * FROM webhook_events WHERE webhook_id = :webhook_id ORDER BY created_at DESC";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['webhook_id' => $webhookId]);
        $event = $stmt->fetch();
        
        if ($event && $event['payload']) {
            $event['payload'] = json_decode($event['payload'], true);
        }
        
        return $event ?: null;
    }

    public function updateStatus(int $id, string $status, ?string $errorMessage = null): bool
    {
        $sql = "UPDATE webhook_events 
                SET status = :status, 
                    error_message = :error_message,
                    updated_at = NOW() 
                WHERE id = :id";
        
        $stmt = $this->db->prepare($sql);
        return $stmt->execute([
            'id' => $id,
            'status' => $status,
            'error_message' => $errorMessage,
        ]);
    }

    public function incrementRetry(int $id, ?string $nextRetryAt = null): bool
    {
        $sql = "UPDATE webhook_events 
                SET retry_count = retry_count + 1,
                    next_retry_at = :next_retry_at,
                    updated_at = NOW() 
                WHERE id = :id";
        
        $stmt = $this->db->prepare($sql);
        return $stmt->execute([
            'id' => $id,
            'next_retry_at' => $nextRetryAt,
        ]);
    }

    public function findPendingRetries(): array
    {
        $sql = "SELECT * FROM webhook_events 
                WHERE status = 'failed' 
                AND retry_count < :max_retries
                AND (next_retry_at IS NULL OR next_retry_at <= NOW())
                ORDER BY created_at ASC";
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['max_retries' => \App\Core\Config::get('webhook.max_retries', 3)]);
        $events = $stmt->fetchAll();
        
        foreach ($events as &$event) {
            if ($event['payload']) {
                $event['payload'] = json_decode($event['payload'], true);
            }
        }
        
        return $events;
    }

    public function findAll(int $limit = 50, int $offset = 0, ?string $status = null, ?string $source = null): array
    {
        $sql = "SELECT * FROM webhook_events WHERE 1=1";
        $params = [];

        if ($status) {
            $sql .= " AND status = :status";
            $params['status'] = $status;
        }

        if ($source) {
            $sql .= " AND source = :source";
            $params['source'] = $source;
        }

        $sql .= " ORDER BY created_at DESC LIMIT :limit OFFSET :offset";
        $params['limit'] = $limit;
        $params['offset'] = $offset;

        $stmt = $this->db->prepare($sql);
        
        foreach ($params as $key => $value) {
            if ($key === 'limit' || $key === 'offset') {
                $stmt->bindValue(':' . $key, $value, \PDO::PARAM_INT);
            } else {
                $stmt->bindValue(':' . $key, $value);
            }
        }
        
        $stmt->execute();
        $events = $stmt->fetchAll();
        
        foreach ($events as &$event) {
            if ($event['payload']) {
                $event['payload'] = json_decode($event['payload'], true);
            }
        }
        
        return $events;
    }
}
