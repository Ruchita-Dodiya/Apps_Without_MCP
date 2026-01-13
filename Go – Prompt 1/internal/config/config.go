package config

import (
	"os"
	"strconv"
	"time"
)

type Config struct {
	Port            string
	DatabaseURL     string
	JWTSecret       string
	JWTExpiration   time.Duration
	RefreshExpiration time.Duration
	SessionExpiration time.Duration
	CleanupInterval  time.Duration
	LogLevel        string
}

func Load() *Config {
	port := getEnv("PORT", "8080")
	databaseURL := getEnv("DATABASE_URL", "root:password@tcp(localhost:3306)/session_manager?charset=utf8mb4&parseTime=True&loc=Local")
	jwtSecret := getEnv("JWT_SECRET", "your-secret-key-change-in-production")
	
	jwtExpiration := getDurationEnv("JWT_EXPIRATION", 15*time.Minute)
	refreshExpiration := getDurationEnv("REFRESH_EXPIRATION", 7*24*time.Hour)
	sessionExpiration := getDurationEnv("SESSION_EXPIRATION", 24*time.Hour)
	cleanupInterval := getDurationEnv("CLEANUP_INTERVAL", 1*time.Hour)
	logLevel := getEnv("LOG_LEVEL", "info")

	return &Config{
		Port:              port,
		DatabaseURL:        databaseURL,
		JWTSecret:         jwtSecret,
		JWTExpiration:     jwtExpiration,
		RefreshExpiration: refreshExpiration,
		SessionExpiration: sessionExpiration,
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

func getDurationEnv(key string, defaultValue time.Duration) time.Duration {
	if value := os.Getenv(key); value != "" {
		if duration, err := time.ParseDuration(value); err == nil {
			return duration
		}
	}
	return defaultValue
}
