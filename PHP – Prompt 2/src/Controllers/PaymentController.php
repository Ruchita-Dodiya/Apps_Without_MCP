<?php

namespace App\Controllers;

use App\Core\Response;
use App\Services\PaymentProcessor;
use App\Models\Transaction;

class PaymentController
{
    private PaymentProcessor $paymentProcessor;
    private Transaction $transactionModel;

    public function __construct()
    {
        $this->paymentProcessor = new PaymentProcessor();
        $this->transactionModel = new Transaction();
    }

    public function process(array $params = []): void
    {
        $data = json_decode(file_get_contents('php://input'), true);
        
        if (!$data) {
            Response::error('Invalid request data', 400);
        }

        try {
            $result = $this->paymentProcessor->processPayment($data);
            
            if ($result['status'] === 'failed') {
                Response::error($result['failure_reason'], 402, [
                    'transaction_id' => $result['transaction_id'],
                    'status' => $result['status'],
                ]);
            }

            Response::success($result, 'Payment processed successfully');
        } catch (\Exception $e) {
            Response::error('Payment processing failed: ' . $e->getMessage(), 500);
        }
    }

    public function status(array $params): void
    {
        $transactionId = $params['transaction_id'] ?? null;
        
        if (!$transactionId) {
            Response::error('Transaction ID is required', 400);
        }

        $status = $this->paymentProcessor->getTransactionStatus($transactionId);
        
        if (!$status) {
            Response::error('Transaction not found', 404);
        }

        Response::success($status);
    }

    public function list(array $params = []): void
    {
        $limit = isset($_GET['limit']) ? (int) $_GET['limit'] : 50;
        $offset = isset($_GET['offset']) ? (int) $_GET['offset'] : 0;
        $status = $_GET['status'] ?? null;

        $transactions = $this->transactionModel->findAll($limit, $offset, $status);
        
        Response::success($transactions);
    }

    public function show(array $params): void
    {
        $id = (int) ($params['id'] ?? 0);
        
        if ($id <= 0) {
            Response::error('Invalid transaction ID', 400);
        }

        $transaction = $this->transactionModel->findById($id);
        
        if (!$transaction) {
            Response::error('Transaction not found', 404);
        }

        Response::success($transaction);
    }
}
