package repository

import (
	"github.com/example/session-manager/internal/config"
	"github.com/example/session-manager/internal/models"
	"gorm.io/driver/mysql"
	"gorm.io/gorm"
)

func InitializeDB(cfg *config.Config) (*gorm.DB, error) {
	db, err := gorm.Open(mysql.Open(cfg.DatabaseURL), &gorm.Config{})
	if err != nil {
		return nil, err
	}
	return db, nil
}

func RunMigrations(db *gorm.DB) error {
	return db.AutoMigrate(
		&models.User{},
		&models.Session{},
	)
}
