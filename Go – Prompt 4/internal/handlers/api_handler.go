package handlers

import (
	"encoding/json"
	"net/http"

	"github.com/example/config-service/internal/config"
	"github.com/sirupsen/logrus"
)

type APIHandler struct {
	config *config.Config
	logger *logrus.Logger
}

func NewAPIHandler(logger *logrus.Logger) *APIHandler {
	cfg, _ := config.Load()
	return &APIHandler{
		config: cfg,
		logger: logger,
	}
}

func (h *APIHandler) GetInfo(w http.ResponseWriter, r *http.Request) {
	info := map[string]interface{}{
		"app_name":     h.config.AppName,
		"environment":  h.config.Environment,
		"version":      "1.0.0",
		"features": map[string]bool{
			"feature_a": h.config.Features.FeatureA,
			"feature_b": h.config.Features.FeatureB,
		},
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(info)
}

func (h *APIHandler) GetConfig(w http.ResponseWriter, r *http.Request) {
	// Return safe configuration (without sensitive data)
	safeConfig := map[string]interface{}{
		"app_name":    h.config.AppName,
		"environment": h.config.Environment,
		"port":        h.config.Port,
		"log_level":   h.config.LogLevel,
		"database": map[string]interface{}{
			"host":    h.config.Database.Host,
			"port":    h.config.Database.Port,
			"name":    h.config.Database.Name,
			"enabled": h.config.Database.Enabled,
		},
		"redis": map[string]interface{}{
			"host":    h.config.Redis.Host,
			"port":    h.config.Redis.Port,
			"enabled": h.config.Redis.Enabled,
		},
		"features": map[string]bool{
			"feature_a": h.config.Features.FeatureA,
			"feature_b": h.config.Features.FeatureB,
		},
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(safeConfig)
}
