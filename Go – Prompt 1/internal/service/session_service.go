package service

import (
	"context"
	"errors"
	"time"

	"github.com/example/session-manager/internal/config"
	"github.com/example/session-manager/internal/models"
	"github.com/example/session-manager/internal/repository"
	"golang.org/x/crypto/bcrypt"
	"github.com/sirupsen/logrus"
)

type SessionService struct {
	sessionRepo *repository.SessionRepository
	userRepo    *repository.UserRepository
	tokenService *TokenService
	config      *config.Config
	logger      *logrus.Logger
}

func NewSessionService(
	sessionRepo *repository.SessionRepository,
	userRepo *repository.UserRepository,
	cfg *config.Config,
	logger *logrus.Logger,
) *SessionService {
	return &SessionService{
		sessionRepo: sessionRepo,
		userRepo:    userRepo,
		tokenService: NewTokenService(cfg, logger),
		config:      cfg,
		logger:      logger,
	}
}

func (s *SessionService) CreateSession(userID uint, ipAddress, userAgent string) (*models.Session, string, string, error) {
	// Generate tokens
	refreshToken, err := s.tokenService.GenerateRefreshToken()
	if err != nil {
		return nil, "", "", err
	}

	// Create session
	session := &models.Session{
		UserID:          userID,
		RefreshToken:    refreshToken,
		ExpiresAt:       time.Now().Add(s.config.JWTExpiration),
		RefreshExpiresAt: time.Now().Add(s.config.RefreshExpiration),
		IPAddress:       ipAddress,
		UserAgent:       userAgent,
		IsActive:        true,
	}

	if err := s.sessionRepo.Create(session); err != nil {
		s.logger.WithError(err).Error("Failed to create session")
		return nil, "", "", err
	}

	// Generate access token with session ID
	accessToken, err := s.tokenService.GenerateAccessToken(userID, session.ID)
	if err != nil {
		return nil, "", "", err
	}

	// Update session with access token
	session.Token = accessToken
	if err := s.sessionRepo.UpdateToken(session.ID, accessToken); err != nil {
		s.logger.WithError(err).Error("Failed to update session token")
	}

	s.logger.WithFields(logrus.Fields{
		"user_id":    userID,
		"session_id": session.ID,
		"ip_address": ipAddress,
	}).Info("Session created")

	return session, accessToken, refreshToken, nil
}

func (s *SessionService) ValidateSession(token string) (*models.Session, error) {
	// Validate token
	claims, err := s.tokenService.ValidateToken(token)
	if err != nil {
		return nil, err
	}

	// Get session from database
	session, err := s.sessionRepo.FindByToken(token)
	if err != nil {
		return nil, errors.New("session not found")
	}

	// Check if session is active
	if !session.IsActive {
		return nil, errors.New("session is not active")
	}

	// Check expiration
	if time.Now().After(session.ExpiresAt) {
		return nil, errors.New("session expired")
	}

	// Verify session ID matches
	if session.ID != claims.SessionID {
		return nil, errors.New("session ID mismatch")
	}

	return session, nil
}

func (s *SessionService) RefreshSession(refreshToken string) (*models.Session, string, string, error) {
	// Validate refresh token
	if err := s.tokenService.ValidateRefreshToken(refreshToken); err != nil {
		return nil, "", "", errors.New("invalid refresh token")
	}

	// Find session by refresh token
	session, err := s.sessionRepo.FindByRefreshToken(refreshToken)
	if err != nil {
		return nil, "", "", errors.New("session not found")
	}

	// Check if session is active
	if !session.IsActive {
		return nil, "", "", errors.New("session is not active")
	}

	// Check refresh token expiration
	if time.Now().After(session.RefreshExpiresAt) {
		return nil, "", "", errors.New("refresh token expired")
	}

	// Generate new tokens
	newRefreshToken, err := s.tokenService.GenerateRefreshToken()
	if err != nil {
		return nil, "", "", err
	}

	newAccessToken, err := s.tokenService.GenerateAccessToken(session.UserID, session.ID)
	if err != nil {
		return nil, "", "", err
	}

	// Update session
	session.Token = newAccessToken
	session.RefreshToken = newRefreshToken
	session.ExpiresAt = time.Now().Add(s.config.JWTExpiration)
	session.RefreshExpiresAt = time.Now().Add(s.config.RefreshExpiration)

	if err := s.sessionRepo.Update(session); err != nil {
		return nil, "", "", err
	}

	s.logger.WithFields(logrus.Fields{
		"session_id": session.ID,
		"user_id":    session.UserID,
	}).Info("Session refreshed")

	return session, newAccessToken, newRefreshToken, nil
}

func (s *SessionService) DeleteSession(sessionID uint) error {
	if err := s.sessionRepo.Delete(sessionID); err != nil {
		return err
	}

	s.logger.WithField("session_id", sessionID).Info("Session deleted")
	return nil
}

func (s *SessionService) GetUserSessions(userID uint) ([]models.Session, error) {
	return s.sessionRepo.FindByUserID(userID)
}

func (s *SessionService) AuthenticateUser(email, password string) (*models.User, error) {
	user, err := s.userRepo.FindByEmail(email)
	if err != nil {
		return nil, errors.New("invalid credentials")
	}

	if err := bcrypt.CompareHashAndPassword([]byte(user.Password), []byte(password)); err != nil {
		return nil, errors.New("invalid credentials")
	}

	return user, nil
}

func (s *SessionService) RegisterUser(username, email, password string) (*models.User, error) {
	// Check if user exists
	if _, err := s.userRepo.FindByEmail(email); err == nil {
		return nil, errors.New("user already exists")
	}

	// Hash password
	hashedPassword, err := bcrypt.GenerateFromPassword([]byte(password), bcrypt.DefaultCost)
	if err != nil {
		return nil, err
	}

	user := &models.User{
		Username: username,
		Email:    email,
		Password: string(hashedPassword),
	}

	if err := s.userRepo.Create(user); err != nil {
		return nil, err
	}

	s.logger.WithFields(logrus.Fields{
		"user_id":  user.ID,
		"username": username,
		"email":    email,
	}).Info("User registered")

	return user, nil
}

func (s *SessionService) GetSessionByID(sessionID uint) (*models.Session, error) {
	return s.sessionRepo.FindByID(sessionID)
}

func (s *SessionService) StartCleanup(ctx context.Context) {
	ticker := time.NewTicker(s.config.CleanupInterval)
	defer ticker.Stop()

	for {
		select {
		case <-ctx.Done():
			return
		case <-ticker.C:
			if err := s.sessionRepo.DeleteExpired(); err != nil {
				s.logger.WithError(err).Error("Failed to cleanup expired sessions")
			} else {
				s.logger.Info("Cleaned up expired sessions")
			}
		}
	}
}

