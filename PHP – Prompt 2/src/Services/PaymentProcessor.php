<?php

namespace App\Services;

use App\Core\Config;
use App\Core\Logger;
use App\Models\Transaction;

class PaymentProcessor
{
    private Transaction $transactionModel;
    private Logger $logger;
    private float $failureRate;
    private int $processingDelay;

    public function __construct()
    {
        $this->transactionModel = new Transaction();
        $this->logger = Logger::getInstance();
        $this->failureRate = Config::get('payment.failure_rate', 0.1);
        $this->processingDelay = Config::get('payment.processing_delay', 2);
    }

    public function processPayment(array $paymentData): array
    {
        $transactionId = $this->generateTransactionId();
        
        $this->logger->info('Payment processing started', [
            'transaction_id' => $transactionId,
            'merchant_id' => $paymentData['merchant_id'],
            'amount' => $paymentData['amount'],
        ]);

        // Create transaction record
        $transaction = $this->transactionModel->create([
            'transaction_id' => $transactionId,
            'merchant_id' => $paymentData['merchant_id'],
            'amount' => $paymentData['amount'],
            'currency' => $paymentData['currency'] ?? 'USD',
            'payment_method' => $paymentData['payment_method'] ?? 'card',
            'card_number' => $paymentData['card_number'] ?? '',
            'card_holder' => $paymentData['card_holder'] ?? '',
            'status' => 'processing',
        ]);

        // Simulate processing delay
        sleep($this->processingDelay);

        // Simulate failure scenarios
        $failureScenario = $this->simulateFailure($paymentData);

        if ($failureScenario) {
            $this->transactionModel->updateStatus(
                $transaction['id'],
                'failed',
                $failureScenario['reason']
            );

            $this->logger->error('Payment processing failed', [
                'transaction_id' => $transactionId,
                'reason' => $failureScenario['reason'],
            ]);

            return [
                'transaction_id' => $transactionId,
                'status' => 'failed',
                'failure_reason' => $failureScenario['reason'],
            ];
        }

        // Success
        $this->transactionModel->updateStatus($transaction['id'], 'completed');

        $this->logger->info('Payment processing completed', [
            'transaction_id' => $transactionId,
            'status' => 'completed',
        ]);

        return [
            'transaction_id' => $transactionId,
            'status' => 'completed',
            'amount' => $paymentData['amount'],
            'currency' => $paymentData['currency'] ?? 'USD',
        ];
    }

    private function simulateFailure(array $paymentData): ?array
    {
        // Random failure based on configured rate
        if (mt_rand(1, 100) <= ($this->failureRate * 100)) {
            $reasons = [
                'insufficient_funds',
                'card_declined',
                'expired_card',
                'invalid_card_number',
                'network_error',
            ];
            return [
                'reason' => $reasons[array_rand($reasons)],
            ];
        }

        // Validate card number (simple Luhn check)
        if (isset($paymentData['card_number']) && !$this->validateCardNumber($paymentData['card_number'])) {
            return ['reason' => 'invalid_card_number'];
        }

        // Check amount limits
        $amount = (float) $paymentData['amount'];
        $minAmount = Config::get('payment.min_amount', 0.01);
        $maxAmount = Config::get('payment.max_amount', 10000);

        if ($amount < $minAmount) {
            return ['reason' => 'amount_below_minimum'];
        }

        if ($amount > $maxAmount) {
            return ['reason' => 'amount_exceeds_maximum'];
        }

        // Simulate expired card (if card number ends with certain digits)
        if (isset($paymentData['card_number'])) {
            $lastDigit = substr($paymentData['card_number'], -1);
            if ($lastDigit == '0' || $lastDigit == '1') {
                return ['reason' => 'expired_card'];
            }
        }

        return null;
    }

    private function validateCardNumber(string $cardNumber): bool
    {
        // Remove spaces and dashes
        $cardNumber = preg_replace('/[\s-]/', '', $cardNumber);
        
        // Check if it's numeric and has valid length
        if (!ctype_digit($cardNumber) || strlen($cardNumber) < 13 || strlen($cardNumber) > 19) {
            return false;
        }

        // Luhn algorithm validation
        $sum = 0;
        $numDigits = strlen($cardNumber);
        $parity = $numDigits % 2;

        for ($i = 0; $i < $numDigits; $i++) {
            $digit = (int) $cardNumber[$i];
            if ($i % 2 == $parity) {
                $digit *= 2;
            }
            if ($digit > 9) {
                $digit -= 9;
            }
            $sum += $digit;
        }

        return ($sum % 10) == 0;
    }

    private function generateTransactionId(): string
    {
        return 'TXN' . date('YmdHis') . mt_rand(1000, 9999);
    }

    public function getTransactionStatus(string $transactionId): ?array
    {
        $transaction = $this->transactionModel->findByTransactionId($transactionId);
        
        if (!$transaction) {
            return null;
        }

        return [
            'transaction_id' => $transaction['transaction_id'],
            'status' => $transaction['status'],
            'amount' => $transaction['amount'],
            'currency' => $transaction['currency'],
            'failure_reason' => $transaction['failure_reason'],
            'created_at' => $transaction['created_at'],
            'updated_at' => $transaction['updated_at'],
        ];
    }
}
