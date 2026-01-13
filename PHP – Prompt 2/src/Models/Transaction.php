<?php

namespace App\Models;

use App\Core\Database;

class Transaction
{
    private \PDO $db;

    public function __construct()
    {
        $this->db = Database::getInstance();
    }

    public function create(array $data): array
    {
        $sql = "INSERT INTO transactions 
                (transaction_id, merchant_id, amount, currency, payment_method, 
                 card_number, card_holder, status, failure_reason, created_at) 
                VALUES 
                (:transaction_id, :merchant_id, :amount, :currency, :payment_method, 
                 :card_number, :card_holder, :status, :failure_reason, NOW())";
        
        $stmt = $this->db->prepare($sql);
        $stmt->execute([
            'transaction_id' => $data['transaction_id'],
            'merchant_id' => $data['merchant_id'],
            'amount' => $data['amount'],
            'currency' => $data['currency'],
            'payment_method' => $data['payment_method'],
            'card_number' => $this->maskCardNumber($data['card_number'] ?? ''),
            'card_holder' => $data['card_holder'] ?? '',
            'status' => $data['status'] ?? 'pending',
            'failure_reason' => $data['failure_reason'] ?? null,
        ]);

        return $this->findById($this->db->lastInsertId());
    }

    public function findById(int $id): ?array
    {
        $sql = "SELECT * FROM transactions WHERE id = :id";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['id' => $id]);
        return $stmt->fetch() ?: null;
    }

    public function findByTransactionId(string $transactionId): ?array
    {
        $sql = "SELECT * FROM transactions WHERE transaction_id = :transaction_id";
        $stmt = $this->db->prepare($sql);
        $stmt->execute(['transaction_id' => $transactionId]);
        return $stmt->fetch() ?: null;
    }

    public function updateStatus(int $id, string $status, ?string $failureReason = null): bool
    {
        $sql = "UPDATE transactions 
                SET status = :status, 
                    failure_reason = :failure_reason,
                    updated_at = NOW() 
                WHERE id = :id";
        
        $stmt = $this->db->prepare($sql);
        return $stmt->execute([
            'id' => $id,
            'status' => $status,
            'failure_reason' => $failureReason,
        ]);
    }

    public function findAll(int $limit = 50, int $offset = 0, ?string $status = null): array
    {
        $sql = "SELECT * FROM transactions";
        
        if ($status) {
            $sql .= " WHERE status = :status";
        }
        
        $sql .= " ORDER BY created_at DESC LIMIT :limit OFFSET :offset";
        
        $stmt = $this->db->prepare($sql);
        
        if ($status) {
            $stmt->bindValue(':status', $status);
        }
        
        $stmt->bindValue(':limit', $limit, \PDO::PARAM_INT);
        $stmt->bindValue(':offset', $offset, \PDO::PARAM_INT);
        $stmt->execute();
        
        return $stmt->fetchAll();
    }

    private function maskCardNumber(string $cardNumber): string
    {
        if (strlen($cardNumber) <= 4) {
            return str_repeat('*', strlen($cardNumber));
        }
        return str_repeat('*', strlen($cardNumber) - 4) . substr($cardNumber, -4);
    }
}
