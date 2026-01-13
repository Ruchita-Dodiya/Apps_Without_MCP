package repository

import (
	"time"

	"github.com/example/session-manager/internal/models"
	"gorm.io/gorm"
)

type SessionRepository struct {
	db *gorm.DB
}

func NewSessionRepository(db *gorm.DB) *SessionRepository {
	return &SessionRepository{db: db}
}

func (r *SessionRepository) Create(session *models.Session) error {
	return r.db.Create(session).Error
}

func (r *SessionRepository) FindByToken(token string) (*models.Session, error) {
	var session models.Session
	err := r.db.Where("token = ? AND is_active = ?", token, true).
		First(&session).Error
	if err != nil {
		return nil, err
	}
	return &session, nil
}

func (r *SessionRepository) FindByRefreshToken(refreshToken string) (*models.Session, error) {
	var session models.Session
	err := r.db.Where("refresh_token = ? AND is_active = ?", refreshToken, true).
		First(&session).Error
	if err != nil {
		return nil, err
	}
	return &session, nil
}

func (r *SessionRepository) FindByUserID(userID uint) ([]models.Session, error) {
	var sessions []models.Session
	err := r.db.Where("user_id = ? AND is_active = ?", userID, true).
		Order("created_at DESC").
		Find(&sessions).Error
	return sessions, err
}

func (r *SessionRepository) FindByID(id uint) (*models.Session, error) {
	var session models.Session
	err := r.db.First(&session, id).Error
	if err != nil {
		return nil, err
	}
	return &session, nil
}

func (r *SessionRepository) Delete(id uint) error {
	return r.db.Model(&models.Session{}).
		Where("id = ?", id).
		Update("is_active", false).Error
}

func (r *SessionRepository) DeleteByToken(token string) error {
	return r.db.Model(&models.Session{}).
		Where("token = ?", token).
		Update("is_active", false).Error
}

func (r *SessionRepository) DeleteExpired() error {
	now := time.Now()
	return r.db.Model(&models.Session{}).
		Where("expires_at < ? OR refresh_expires_at < ?", now, now).
		Update("is_active", false).Error
}

func (r *SessionRepository) DeleteByUserID(userID uint) error {
	return r.db.Model(&models.Session{}).
		Where("user_id = ?", userID).
		Update("is_active", false).Error
}

func (r *SessionRepository) UpdateToken(sessionID uint, token string) error {
	return r.db.Model(&models.Session{}).
		Where("id = ?", sessionID).
		Update("token", token).Error
}

func (r *SessionRepository) Update(session *models.Session) error {
	return r.db.Save(session).Error
}
