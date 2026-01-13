package service

import (
	"fmt"
	"net"
	"time"

	"github.com/example/config-service/internal/config"
	"github.com/sirupsen/logrus"
)

type HealthService struct {
	config *config.Config
	logger *logrus.Logger
}

func NewHealthService(cfg *config.Config, logger *logrus.Logger) *HealthService {
	return &HealthService{
		config: cfg,
		logger: logger,
	}
}

type HealthStatus struct {
	Status    string            `json:"status"`
	Timestamp string            `json:"timestamp"`
	Checks    map[string]string `json:"checks,omitempty"`
}

func (hs *HealthService) CheckHealth() HealthStatus {
	return HealthStatus{
		Status:    "healthy",
		Timestamp: time.Now().UTC().Format(time.RFC3339),
	}
}

func (hs *HealthService) CheckReadiness() HealthStatus {
	checks := make(map[string]string)
	allReady := true

	// Check database if enabled
	if hs.config.Database.Enabled {
		if hs.checkDatabase() {
			checks["database"] = "ready"
		} else {
			checks["database"] = "not_ready"
			allReady = false
		}
	} else {
		checks["database"] = "disabled"
	}

	// Check Redis if enabled
	if hs.config.Redis.Enabled {
		if hs.checkRedis() {
			checks["redis"] = "ready"
		} else {
			checks["redis"] = "not_ready"
			allReady = false
		}
	} else {
		checks["redis"] = "disabled"
	}

	status := "ready"
	if !allReady {
		status = "not_ready"
	}

	return HealthStatus{
		Status:    status,
		Timestamp: time.Now().UTC().Format(time.RFC3339),
		Checks:    checks,
	}
}

func (hs *HealthService) CheckLiveness() HealthStatus {
	return HealthStatus{
		Status:    "alive",
		Timestamp: time.Now().UTC().Format(time.RFC3339),
	}
}

func (hs *HealthService) checkDatabase() bool {
	address := net.JoinHostPort(hs.config.Database.Host, fmt.Sprintf("%d", hs.config.Database.Port))
	conn, err := net.DialTimeout("tcp", address, 2*time.Second)
	if err != nil {
		hs.logger.WithError(err).Debug("Database connection check failed")
		return false
	}
	defer conn.Close()
	return true
}

func (hs *HealthService) checkRedis() bool {
	address := net.JoinHostPort(hs.config.Redis.Host, fmt.Sprintf("%d", hs.config.Redis.Port))
	conn, err := net.DialTimeout("tcp", address, 2*time.Second)
	if err != nil {
		hs.logger.WithError(err).Debug("Redis connection check failed")
		return false
	}
	defer conn.Close()
	return true
}
