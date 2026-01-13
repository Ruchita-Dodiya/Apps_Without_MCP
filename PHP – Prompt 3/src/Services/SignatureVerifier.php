<?php

namespace App\Services;

use App\Core\Logger;

class SignatureVerifier
{
    private Logger $logger;

    public function __construct()
    {
        $this->logger = Logger::getInstance();
    }

    /**
     * Verify webhook signature
     * Supports multiple signature algorithms: HMAC-SHA256, HMAC-SHA1, HMAC-SHA512
     */
    public function verify(string $payload, string $signature, string $secret, string $algorithm = 'sha256'): bool
    {
        if (empty($signature) || empty($secret)) {
            $this->logger->warning('Signature verification failed: Missing signature or secret');
            return false;
        }

        // Calculate expected signature
        $expectedSignature = hash_hmac($algorithm, $payload, $secret);

        // Compare signatures (timing-safe comparison)
        $isValid = hash_equals($expectedSignature, $signature);

        if (!$isValid) {
            $this->logger->warning('Signature verification failed', [
                'algorithm' => $algorithm,
                'expected' => substr($expectedSignature, 0, 10) . '...',
                'received' => substr($signature, 0, 10) . '...',
            ]);
        } else {
            $this->logger->debug('Signature verification successful', [
                'algorithm' => $algorithm,
            ]);
        }

        return $isValid;
    }

    /**
     * Verify signature from header (supports multiple formats)
     */
    public function verifyFromHeader(string $payload, string $signatureHeader, string $secret, string $source = 'default'): bool
    {
        // Handle different signature formats
        // Format 1: sha256=signature
        // Format 2: signature
        // Format 3: v1=signature

        $algorithm = 'sha256'; // Default

        if (strpos($signatureHeader, '=') !== false) {
            [$algorithmPart, $signature] = explode('=', $signatureHeader, 2);
            
            // Extract algorithm from format like "sha256" or "v1"
            if (strpos($algorithmPart, 'sha') === 0) {
                $algorithm = $algorithmPart;
            } elseif ($algorithmPart === 'v1') {
                $algorithm = 'sha256';
            }
        } else {
            $signature = $signatureHeader;
        }

        return $this->verify($payload, $signature, $secret, $algorithm);
    }

    /**
     * Extract signature from headers
     */
    public function extractSignatureFromHeaders(array $headers, string $headerName = 'X-Webhook-Signature'): ?string
    {
        // Try different header name variations
        $possibleHeaders = [
            $headerName,
            strtolower($headerName),
            str_replace('-', '_', $headerName),
            'HTTP_' . strtoupper(str_replace('-', '_', $headerName)),
        ];

        foreach ($possibleHeaders as $header) {
            if (isset($headers[$header])) {
                return $headers[$header];
            }
        }

        // Try getallheaders() if available
        $allHeaders = getallheaders();
        if ($allHeaders) {
            foreach ($allHeaders as $key => $value) {
                if (strcasecmp($key, $headerName) === 0) {
                    return $value;
                }
            }
        }

        return null;
    }
}
