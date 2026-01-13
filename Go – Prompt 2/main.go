package main

import (
	"context"
	"log"
	"net/http"
	"os"
	"os/signal"
	"syscall"
	"time"

	"github.com/example/rate-limiter/internal/config"
	"github.com/example/rate-limiter/internal/handlers"
	"github.com/example/rate-limiter/internal/middleware"
	"github.com/example/rate-limiter/internal/service"
	"github.com/gorilla/mux"
	"github.com/sirupsen/logrus"
)

func main() {
	// Initialize logger
	logger := logrus.New()
	logger.SetFormatter(&logrus.JSONFormatter{})
	logger.SetLevel(logrus.InfoLevel)

	// Load configuration
	cfg := config.Load()

	// Set log level from config
	if level, err := logrus.ParseLevel(cfg.LogLevel); err == nil {
		logger.SetLevel(level)
	}

	// Initialize rate limiter service
	rateLimiter := service.NewRateLimiter(cfg, logger)

	// Start cleanup goroutine
	go rateLimiter.StartCleanup(context.Background())

	// Initialize handlers
	apiHandler := handlers.NewAPIHandler(logger)

	// Setup router
	router := mux.NewRouter()

	// Health check (no rate limiting)
	router.HandleFunc("/health", handlers.HealthCheck).Methods("GET")

	// API routes with rate limiting
	api := router.PathPrefix("/api").Subrouter()
	api.Use(middleware.RateLimitMiddleware(rateLimiter, logger))
	api.Use(middleware.LoggingMiddleware(logger))

	api.HandleFunc("/users", apiHandler.GetUsers).Methods("GET")
	api.HandleFunc("/users/{id}", apiHandler.GetUser).Methods("GET")
	api.HandleFunc("/users", apiHandler.CreateUser).Methods("POST")
	api.HandleFunc("/users/{id}", apiHandler.UpdateUser).Methods("PUT")
	api.HandleFunc("/users/{id}", apiHandler.DeleteUser).Methods("DELETE")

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
