package service

import (
	"context"
	"sync"
	"time"

	"github.com/example/rate-limiter/internal/config"
	"github.com/sirupsen/logrus"
)

type RateLimiter struct {
	config     *config.Config
	logger     *logrus.Logger
	clients    map[string]*ClientLimiter
	mu         sync.RWMutex
}

type ClientLimiter struct {
	Requests   []time.Time
	WindowStart time.Time
	mu         sync.Mutex
}

type RateLimitResult struct {
	Allowed   bool
	Remaining int
	ResetTime time.Time
	Limit     int
}

func NewRateLimiter(cfg *config.Config, logger *logrus.Logger) *RateLimiter {
	return &RateLimiter{
		config:  cfg,
		logger:  logger,
		clients: make(map[string]*ClientLimiter),
	}
}

func (rl *RateLimiter) CheckLimit(ip string) *RateLimitResult {
	if !rl.config.RateLimitEnabled {
		return &RateLimitResult{
			Allowed:   true,
			Remaining: rl.config.RateLimitRequests,
			ResetTime: time.Now().Add(rl.config.RateLimitWindow),
			Limit:     rl.config.RateLimitRequests,
		}
	}

	rl.mu.Lock()
	client, exists := rl.clients[ip]
	if !exists {
		client = &ClientLimiter{
			Requests:    make([]time.Time, 0),
			WindowStart: time.Now(),
		}
		rl.clients[ip] = client
	}
	rl.mu.Unlock()

	client.mu.Lock()
	defer client.mu.Unlock()

	now := time.Now()
	windowStart := now.Add(-rl.config.RateLimitWindow)

	// Remove requests outside the current window
	validRequests := make([]time.Time, 0)
	for _, reqTime := range client.Requests {
		if reqTime.After(windowStart) {
			validRequests = append(validRequests, reqTime)
		}
	}
	client.Requests = validRequests

	// Check if limit exceeded
	allowed := len(client.Requests) < rl.config.RateLimitRequests

	if allowed {
		// Add current request
		client.Requests = append(client.Requests, now)
		client.WindowStart = windowStart
	}

	remaining := rl.config.RateLimitRequests - len(client.Requests)
	if remaining < 0 {
		remaining = 0
	}

	resetTime := now.Add(rl.config.RateLimitWindow)
	if len(client.Requests) > 0 {
		oldestRequest := client.Requests[0]
		resetTime = oldestRequest.Add(rl.config.RateLimitWindow)
	}

	return &RateLimitResult{
		Allowed:   allowed,
		Remaining: remaining,
		ResetTime: resetTime,
		Limit:     rl.config.RateLimitRequests,
	}
}

func (rl *RateLimiter) StartCleanup(ctx context.Context) {
	ticker := time.NewTicker(rl.config.CleanupInterval)
	defer ticker.Stop()

	for {
		select {
		case <-ctx.Done():
			return
		case <-ticker.C:
			rl.cleanup()
		}
	}
}

func (rl *RateLimiter) cleanup() {
	rl.mu.Lock()
	defer rl.mu.Unlock()

	now := time.Now()
	windowStart := now.Add(-rl.config.RateLimitWindow)

	// Remove clients with no recent requests
	for ip, client := range rl.clients {
		client.mu.Lock()
		if len(client.Requests) == 0 || 
		   (len(client.Requests) > 0 && client.Requests[len(client.Requests)-1].Before(windowStart)) {
			delete(rl.clients, ip)
			rl.logger.WithField("ip", ip).Debug("Cleaned up inactive client")
		}
		client.mu.Unlock()
	}

	rl.logger.Debug("Rate limiter cleanup completed")
}

func (rl *RateLimiter) GetStats(ip string) *RateLimitResult {
	rl.mu.RLock()
	client, exists := rl.clients[ip]
	rl.mu.RUnlock()

	if !exists {
		return &RateLimitResult{
			Allowed:   true,
			Remaining: rl.config.RateLimitRequests,
			ResetTime: time.Now().Add(rl.config.RateLimitWindow),
			Limit:     rl.config.RateLimitRequests,
		}
	}

	client.mu.Lock()
	defer client.mu.Unlock()

	now := time.Now()
	windowStart := now.Add(-rl.config.RateLimitWindow)

	// Count valid requests
	validCount := 0
	for _, reqTime := range client.Requests {
		if reqTime.After(windowStart) {
			validCount++
		}
	}

	remaining := rl.config.RateLimitRequests - validCount
	if remaining < 0 {
		remaining = 0
	}

	resetTime := now.Add(rl.config.RateLimitWindow)
	if len(client.Requests) > 0 {
		oldestRequest := client.Requests[0]
		resetTime = oldestRequest.Add(rl.config.RateLimitWindow)
	}

	return &RateLimitResult{
		Allowed:   validCount < rl.config.RateLimitRequests,
		Remaining: remaining,
		ResetTime: resetTime,
		Limit:     rl.config.RateLimitRequests,
	}
}
