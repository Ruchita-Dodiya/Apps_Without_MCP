package handlers

import (
	"encoding/json"
	"net/http"

	"github.com/example/config-service/internal/service"
	"github.com/sirupsen/logrus"
)

type HealthHandler struct {
	healthService *service.HealthService
	logger        *logrus.Logger
}

func NewHealthHandler(healthService *service.HealthService, logger *logrus.Logger) *HealthHandler {
	return &HealthHandler{
		healthService: healthService,
		logger:        logger,
	}
}

func (h *HealthHandler) HealthCheck(w http.ResponseWriter, r *http.Request) {
	status := h.healthService.CheckHealth()

	w.Header().Set("Content-Type", "application/json")
	if status.Status == "healthy" {
		w.WriteHeader(http.StatusOK)
	} else {
		w.WriteHeader(http.StatusServiceUnavailable)
	}
	json.NewEncoder(w).Encode(status)
}

func (h *HealthHandler) ReadinessCheck(w http.ResponseWriter, r *http.Request) {
	status := h.healthService.CheckReadiness()

	w.Header().Set("Content-Type", "application/json")
	if status.Status == "ready" {
		w.WriteHeader(http.StatusOK)
	} else {
		w.WriteHeader(http.StatusServiceUnavailable)
	}
	json.NewEncoder(w).Encode(status)
}

func (h *HealthHandler) LivenessCheck(w http.ResponseWriter, r *http.Request) {
	status := h.healthService.CheckLiveness()

	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(http.StatusOK)
	json.NewEncoder(w).Encode(status)
}
