-- Create database
CREATE DATABASE IF NOT EXISTS webhook_verifier CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

USE webhook_verifier;

-- Create webhook_configs table
CREATE TABLE IF NOT EXISTS webhook_configs (
    id INT AUTO_INCREMENT PRIMARY KEY,
    source VARCHAR(100) NOT NULL UNIQUE,
    secret VARCHAR(255),
    signature_algorithm VARCHAR(20) DEFAULT 'sha256',
    allowed_events JSON,
    is_active TINYINT(1) DEFAULT 1,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_source (source),
    INDEX idx_is_active (is_active)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- Create webhook_events table
CREATE TABLE IF NOT EXISTS webhook_events (
    id INT AUTO_INCREMENT PRIMARY KEY,
    webhook_id VARCHAR(50) NOT NULL,
    source VARCHAR(100) NOT NULL,
    event_type VARCHAR(100) NOT NULL,
    payload JSON NOT NULL,
    signature VARCHAR(255),
    status ENUM('pending', 'processing', 'processed', 'failed', 'retrying') DEFAULT 'pending',
    retry_count INT DEFAULT 0,
    next_retry_at TIMESTAMP NULL,
    error_message TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_webhook_id (webhook_id),
    INDEX idx_source (source),
    INDEX idx_status (status),
    INDEX idx_retry (status, retry_count, next_retry_at),
    INDEX idx_created_at (created_at)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- Insert default webhook configurations
INSERT INTO webhook_configs (source, secret, signature_algorithm, allowed_events) VALUES
('stripe', 'whsec_test_secret_key_change_in_production', 'sha256', '["payment.succeeded", "payment.failed", "customer.created"]'),
('github', 'github_webhook_secret_change_in_production', 'sha256', '["push", "pull_request", "issues"]'),
('default', 'default_webhook_secret_change_in_production', 'sha256', NULL)
ON DUPLICATE KEY UPDATE source=source;
