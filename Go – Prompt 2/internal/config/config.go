package config

import (
	"os"
	"strconv"
	"time"
)

type Config struct {
	Port                string
	RateLimitEnabled    bool
	RateLimitRequests   int
	RateLimitWindow     time.Duration
	CleanupInterval     time.Duration
	LogLevel            string
}

func Load() *Config {
	port := getEnv("PORT", "8080")
	rateLimitEnabled := getBoolEnv("RATE_LIMIT_ENABLED", true)
	rateLimitRequests := getIntEnv("RATE_LIMIT_REQUESTS", 100)
	rateLimitWindow := getDurationEnv("RATE_LIMIT_WINDOW", 1*time.Minute)
	cleanupInterval := getDurationEnv("CLEANUP_INTERVAL", 5*time.Minute)
	logLevel := getEnv("LOG_LEVEL", "info")

	return &Config{
		Port:              port,
		RateLimitEnabled:  rateLimitEnabled,
		RateLimitRequests: rateLimitRequests,
		RateLimitWindow:   rateLimitWindow,
		CleanupInterval:   cleanupInterval,
		LogLevel:          logLevel,
	}
}

func getEnv(key, defaultValue string) string {
	if value := os.Getenv(key); value != "" {
		return value
	}
	return defaultValue
}

func getIntEnv(key string, defaultValue int) int {
	if value := os.Getenv(key); value != "" {
		if intValue, err := strconv.Atoi(value); err == nil {
			return intValue
		}
	}
	return defaultValue
}

func getBoolEnv(key string, defaultValue bool) bool {
	if value := os.Getenv(key); value != "" {
		if boolValue, err := strconv.ParseBool(value); err == nil {
			return boolValue
		}
	}
	return defaultValue
}

func getDurationEnv(key string, defaultValue time.Duration) time.Duration {
	if value := os.Getenv(key); value != "" {
		if duration, err := time.ParseDuration(value); err == nil {
			return duration
		}
	}
	return defaultValue
}
