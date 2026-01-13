<?php

namespace App\Controllers;

use App\Core\Response;
use App\Services\WebhookProcessor;
use App\Services\SignatureVerifier;
use App\Models\WebhookEvent;
use App\Core\Logger;

class WebhookController
{
    private WebhookProcessor $webhookProcessor;
    private SignatureVerifier $signatureVerifier;
    private WebhookEvent $webhookEventModel;
    private Logger $logger;

    public function __construct()
    {
        $this->webhookProcessor = new WebhookProcessor();
        $this->signatureVerifier = new SignatureVerifier();
        $this->webhookEventModel = new WebhookEvent();
        $this->logger = Logger::getInstance();
    }

    /**
     * Receive webhook from external system
     */
    public function receive(array $params): void
    {
        $source = $params['source'] ?? 'default';
        
        // Get raw payload
        $rawPayload = file_get_contents('php://input');
        $payload = json_decode($rawPayload, true);

        if (json_last_error() !== JSON_ERROR_NONE) {
            Response::error('Invalid JSON payload', 400);
        }

        // Extract event type from payload or header
        $eventType = $payload['event'] ?? $payload['type'] ?? $_SERVER['HTTP_X_EVENT_TYPE'] ?? 'unknown';

        // Extract signature from headers
        $signatureHeader = \App\Core\Config::get('webhook.signature_header', 'X-Webhook-Signature');
        $signature = $this->signatureVerifier->extractSignatureFromHeaders(
            $_SERVER,
            $signatureHeader
        );

        try {
            $result = $this->webhookProcessor->process($source, $eventType, $payload, $signature);
            
            Response::success($result, 'Webhook received and processed');
        } catch (\Exception $e) {
            $this->logger->error('Webhook processing error', [
                'source' => $source,
                'error' => $e->getMessage(),
            ]);

            Response::error($e->getMessage(), 400);
        }
    }

    /**
     * Get webhook event by ID
     */
    public function show(array $params): void
    {
        $id = (int) ($params['id'] ?? 0);
        
        if ($id <= 0) {
            Response::error('Invalid webhook event ID', 400);
        }

        $event = $this->webhookEventModel->findById($id);
        
        if (!$event) {
            Response::error('Webhook event not found', 404);
        }

        Response::success($event);
    }

    /**
     * List webhook events
     */
    public function list(array $params = []): void
    {
        $limit = isset($_GET['limit']) ? (int) $_GET['limit'] : 50;
        $offset = isset($_GET['offset']) ? (int) $_GET['offset'] : 0;
        $status = $_GET['status'] ?? null;
        $source = $_GET['source'] ?? null;

        $events = $this->webhookEventModel->findAll($limit, $offset, $status, $source);
        
        Response::success($events);
    }

    /**
     * Retry failed webhook
     */
    public function retry(array $params): void
    {
        $id = (int) ($params['id'] ?? 0);
        
        if ($id <= 0) {
            Response::error('Invalid webhook event ID', 400);
        }

        $success = $this->webhookProcessor->retry($id);
        
        if ($success) {
            Response::success(null, 'Webhook retried successfully');
        } else {
            Response::error('Failed to retry webhook', 400);
        }
    }

    /**
     * Process pending retries
     */
    public function processRetries(array $params = []): void
    {
        $processed = $this->webhookProcessor->processPendingRetries();
        
        Response::success([
            'processed' => $processed,
        ], "Processed {$processed} pending retries");
    }
}
