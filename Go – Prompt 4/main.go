package main

import (
	"context"
	"log"
	"net/http"
	"os"
	"os/signal"
	"syscall"
	"time"

	"github.com/example/config-service/internal/config"
	"github.com/example/config-service/internal/handlers"
	"github.com/example/config-service/internal/middleware"
	"github.com/example/config-service/internal/service"
	"github.com/gorilla/mux"
	"github.com/sirupsen/logrus"
)

func main() {
	// Initialize logger
	logger := logrus.New()
	logger.SetFormatter(&logrus.JSONFormatter{})
	logger.SetLevel(logrus.InfoLevel)

	// Load configuration
	cfg, err := config.Load()
	if err != nil {
		log.Fatalf("Failed to load configuration: %v", err)
	}

	// Set log level from config
	if level, err := logrus.ParseLevel(cfg.LogLevel); err == nil {
		logger.SetLevel(level)
	}

	logger.WithFields(logrus.Fields{
		"port":     cfg.Port,
		"env":      cfg.Environment,
		"app_name": cfg.AppName,
	}).Info("Configuration loaded")

	// Initialize health check service
	healthService := service.NewHealthService(cfg, logger)

	// Initialize handlers
	healthHandler := handlers.NewHealthHandler(healthService, logger)
	apiHandler := handlers.NewAPIHandler(logger)

	// Setup router
	router := mux.NewRouter()

	// Health and readiness endpoints (no middleware)
	router.HandleFunc("/health", healthHandler.HealthCheck).Methods("GET")
	router.HandleFunc("/ready", healthHandler.ReadinessCheck).Methods("GET")
	router.HandleFunc("/live", healthHandler.LivenessCheck).Methods("GET")

	// API routes
	api := router.PathPrefix("/api").Subrouter()
	api.Use(middleware.LoggingMiddleware(logger))

	api.HandleFunc("/info", apiHandler.GetInfo).Methods("GET")
	api.HandleFunc("/config", apiHandler.GetConfig).Methods("GET")

	// Setup HTTP server
	srv := &http.Server{
		Addr:         ":" + cfg.Port,
		Handler:      router,
		ReadTimeout:  15 * time.Second,
		WriteTimeout: 15 * time.Second,
		IdleTimeout:  60 * time.Second,
	}

	// Start server in goroutine
	go func() {
		logger.WithField("port", cfg.Port).Info("Starting server")
		if err := srv.ListenAndServe(); err != nil && err != http.ErrServerClosed {
			logger.WithError(err).Fatal("Server failed to start")
		}
	}()

	// Wait for interrupt signal
	quit := make(chan os.Signal, 1)
	signal.Notify(quit, syscall.SIGINT, syscall.SIGTERM)
	<-quit

	logger.Info("Shutting down server...")

	// Graceful shutdown
	ctx, cancel := context.WithTimeout(context.Background(), 30*time.Second)
	defer cancel()

	if err := srv.Shutdown(ctx); err != nil {
		logger.WithError(err).Fatal("Server forced to shutdown")
	}

	logger.Info("Server exited")
}
