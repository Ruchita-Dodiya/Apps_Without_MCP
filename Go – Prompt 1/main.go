package main

import (
	"context"
	"log"
	"net/http"
	"os"
	"os/signal"
	"syscall"
	"time"

	"github.com/example/session-manager/internal/config"
	"github.com/example/session-manager/internal/handlers"
	"github.com/example/session-manager/internal/middleware"
	"github.com/example/session-manager/internal/repository"
	"github.com/example/session-manager/internal/service"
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

	// Initialize database
	db, err := repository.InitializeDB(cfg)
	if err != nil {
		logger.WithError(err).Fatal("Failed to initialize database")
	}

	// Run migrations
	if err := repository.RunMigrations(db); err != nil {
		logger.WithError(err).Fatal("Failed to run migrations")
	}

	// Initialize repositories
	sessionRepo := repository.NewSessionRepository(db)
	userRepo := repository.NewUserRepository(db)

	// Initialize services
	sessionService := service.NewSessionService(sessionRepo, userRepo, cfg, logger)
	tokenService := service.NewTokenService(cfg, logger)

	// Initialize handlers
	authHandler := handlers.NewAuthHandler(sessionService, tokenService, logger)
	sessionHandler := handlers.NewSessionHandler(sessionService, logger)

	// Setup router
	router := mux.NewRouter()

	// Public routes
	router.HandleFunc("/health", handlers.HealthCheck).Methods("GET")
	router.HandleFunc("/api/auth/login", authHandler.Login).Methods("POST")
	router.HandleFunc("/api/auth/register", authHandler.Register).Methods("POST")
	router.HandleFunc("/api/auth/refresh", authHandler.RefreshToken).Methods("POST")

	// Protected routes
	protected := router.PathPrefix("/api").Subrouter()
	protected.Use(middleware.AuthMiddleware(tokenService, logger))
	protected.Use(middleware.LoggingMiddleware(logger))

	protected.HandleFunc("/sessions", sessionHandler.GetSessions).Methods("GET")
	protected.HandleFunc("/sessions/{id}", sessionHandler.GetSession).Methods("GET")
	protected.HandleFunc("/sessions/{id}", sessionHandler.DeleteSession).Methods("DELETE")
	protected.HandleFunc("/sessions/current", sessionHandler.GetCurrentSession).Methods("GET")
	protected.HandleFunc("/sessions/current", sessionHandler.Logout).Methods("DELETE")
	protected.HandleFunc("/auth/me", authHandler.GetCurrentUser).Methods("GET")

	// Start session cleanup goroutine
	go sessionService.StartCleanup(context.Background())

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
