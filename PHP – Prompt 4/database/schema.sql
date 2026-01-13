-- Create database
CREATE DATABASE IF NOT EXISTS feature_flags CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

USE feature_flags;

-- Create feature_flags table
CREATE TABLE IF NOT EXISTS feature_flags (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL UNIQUE,
    is_enabled TINYINT(1) DEFAULT 0,
    description TEXT,
    access_rules JSON,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_name (name),
    INDEX idx_is_enabled (is_enabled)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
