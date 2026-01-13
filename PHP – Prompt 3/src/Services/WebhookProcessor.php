<?php

namespace App\Services;

use App\Core\Config;
use App\Core\Logger;
use App\Models\WebhookEvent;
use App\Models\WebhookConfig;
use App\Services\SignatureVerifier;

class WebhookProcessor
{
    private WebhookEvent $webhookEventModel;
    private WebhookConfig $webhookConfigModel;
    private SignatureVerifier $signatureVerifier;
    private Logger $logger;

    public function __construct()
    {
        $this->webhookEventModel = new WebhookEvent();
        $this->webhookConfigModel = new WebhookConfig();
        $this->signatureVerifier = new SignatureVerifier();
        $this->logger = Logger::getInstance();
    }

    /**
     * Process incoming webhook
     */
    public function process(string $source, string $eventType, array $payload, ?string $signature = null): array
    {
        $webhookId = $this->generateWebhookId();

        $this->logger->info('Webhook received', [
            'webhook_id' => $webhookId,
            'source' => $source,
            'event_type' => $eventType,
        ]);

        // Get webhook configuration
        $config = $this->webhookConfigModel->findBySource($source);

        if (!$config) {
            $this->logger->warning('Webhook configuration not found', ['source' => $source]);
            throw new \Exception("Webhook configuration not found for source: {$source}");
        }

        // Verify signature if secret is configured
        if (!empty($config['secret'])) {
            $rawPayload = json_encode($payload);
            
            if (!$this->signatureVerifier->verify($rawPayload, $signature ?? '', $config['secret'])) {
                $this->logger->error('Webhook signature verification failed', [
                    'webhook_id' => $webhookId,
                    'source' => $source,
                ]);

                // Store failed webhook
                $this->webhookEventModel->create([
                    'webhook_id' => $webhookId,
                    'source' => $source,
                    'event_type' => $eventType,
                    'payload' => $payload,
                    'signature' => $signature,
                    'status' => 'failed',
                    'retry_count' => 0,
                ]);

                throw new \Exception('Invalid webhook signature');
            }
        }

        // Check if event type is allowed
        if (!empty($config['allowed_events']) && !in_array($eventType, $config['allowed_events'])) {
            $this->logger->warning('Event type not allowed', [
                'webhook_id' => $webhookId,
                'source' => $source,
                'event_type' => $eventType,
            ]);

            throw new \Exception("Event type '{$event_type}' is not allowed for source '{$source}'");
        }

        // Process webhook
        try {
            $this->handleWebhook($source, $eventType, $payload);

            // Store successful webhook
            $event = $this->webhookEventModel->create([
                'webhook_id' => $webhookId,
                'source' => $source,
                'event_type' => $eventType,
                'payload' => $payload,
                'signature' => $signature,
                'status' => 'processed',
                'retry_count' => 0,
            ]);

            $this->logger->info('Webhook processed successfully', [
                'webhook_id' => $webhookId,
                'source' => $source,
                'event_type' => $eventType,
            ]);

            return [
                'webhook_id' => $webhookId,
                'status' => 'processed',
                'event' => $event,
            ];

        } catch (\Exception $e) {
            $this->logger->error('Webhook processing failed', [
                'webhook_id' => $webhookId,
                'source' => $source,
                'error' => $e->getMessage(),
            ]);

            // Store failed webhook for retry
            $event = $this->webhookEventModel->create([
                'webhook_id' => $webhookId,
                'source' => $source,
                'event_type' => $eventType,
                'payload' => $payload,
                'signature' => $signature,
                'status' => 'failed',
                'retry_count' => 0,
                'next_retry_at' => $this->calculateNextRetry(0),
            ]);

            throw $e;
        }
    }

    /**
     * Handle webhook processing logic
     */
    private function handleWebhook(string $source, string $eventType, array $payload): void
    {
        // Simulate processing logic
        // In a real application, this would contain business logic
        // For now, we'll just log and simulate potential failures

        $this->logger->debug('Processing webhook', [
            'source' => $source,
            'event_type' => $eventType,
        ]);

        // Simulate processing delay
        usleep(100000); // 0.1 seconds

        // Simulate random failures (5% chance)
        if (mt_rand(1, 100) <= 5) {
            throw new \Exception('Simulated processing failure');
        }
    }

    /**
     * Retry failed webhook
     */
    public function retry(int $eventId): bool
    {
        $event = $this->webhookEventModel->findById($eventId);

        if (!$event) {
            return false;
        }

        if ($event['status'] !== 'failed') {
            return false;
        }

        $maxRetries = Config::get('webhook.max_retries', 3);
        if ($event['retry_count'] >= $maxRetries) {
            $this->logger->warning('Max retries reached', [
                'event_id' => $eventId,
                'retry_count' => $event['retry_count'],
            ]);
            return false;
        }

        try {
            $this->handleWebhook(
                $event['source'],
                $event['event_type'],
                $event['payload']
            );

            $this->webhookEventModel->updateStatus($eventId, 'processed');
            
            $this->logger->info('Webhook retry successful', [
                'event_id' => $eventId,
                'retry_count' => $event['retry_count'] + 1,
            ]);

            return true;

        } catch (\Exception $e) {
            $nextRetry = $this->calculateNextRetry($event['retry_count'] + 1);
            $this->webhookEventModel->incrementRetry($eventId, $nextRetry);
            $this->webhookEventModel->updateStatus($eventId, 'failed', $e->getMessage());

            $this->logger->error('Webhook retry failed', [
                'event_id' => $eventId,
                'retry_count' => $event['retry_count'] + 1,
                'error' => $e->getMessage(),
            ]);

            return false;
        }
    }

    /**
     * Process pending retries
     */
    public function processPendingRetries(): int
    {
        $pendingEvents = $this->webhookEventModel->findPendingRetries();
        $processed = 0;

        foreach ($pendingEvents as $event) {
            if ($this->retry($event['id'])) {
                $processed++;
            }
        }

        $this->logger->info('Processed pending retries', [
            'total' => count($pendingEvents),
            'processed' => $processed,
        ]);

        return $processed;
    }

    /**
     * Calculate next retry time with exponential backoff
     */
    private function calculateNextRetry(int $retryCount): string
    {
        $baseDelay = Config::get('webhook.retry_delay', 60);
        $backoff = Config::get('webhook.retry_backoff', 2.0);
        
        $delay = $baseDelay * pow($backoff, $retryCount);
        
        return date('Y-m-d H:i:s', time() + $delay);
    }

    /**
     * Generate unique webhook ID
     */
    private function generateWebhookId(): string
    {
        return 'WH' . date('YmdHis') . mt_rand(1000, 9999);
    }
}
