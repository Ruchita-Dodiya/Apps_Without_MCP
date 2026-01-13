package config

import (
	"os"
	"strconv"
	"time"
)

type Config struct {
	Port                string
	WorkerCount         int
	TaskQueueSize       int
	TaskTimeout         time.Duration
	LogLevel            string
}

func Load() *Config {
	port := getEnv("PORT", "8080")
	workerCount := getIntEnv("WORKER_COUNT", 5)
	taskQueueSize := getIntEnv("TASK_QUEUE_SIZE", 100)
	taskTimeout := getDurationEnv("TASK_TIMEOUT", 5*time.Minute)
	logLevel := getEnv("LOG_LEVEL", "info")

	return &Config{
		Port:          port,
		WorkerCount:   workerCount,
		TaskQueueSize: taskQueueSize,
		TaskTimeout:   taskTimeout,
		LogLevel:      logLevel,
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

func getDurationEnv(key string, defaultValue time.Duration) time.Duration {
	if value := os.Getenv(key); value != "" {
		if duration, err := time.ParseDuration(value); err == nil {
			return duration
		}
	}
	return defaultValue
}
