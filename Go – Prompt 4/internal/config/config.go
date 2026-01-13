package config

import (
	"fmt"
	"os"
	"strconv"
	"time"

	"gopkg.in/yaml.v3"
)

type Config struct {
	AppName     string        `yaml:"app_name" env:"APP_NAME"`
	Environment string        `yaml:"environment" env:"ENVIRONMENT"`
	Port        string        `yaml:"port" env:"PORT"`
	LogLevel    string        `yaml:"log_level" env:"LOG_LEVEL"`
	
	Database    DatabaseConfig `yaml:"database"`
	Redis       RedisConfig    `yaml:"redis"`
	
	Features    FeaturesConfig `yaml:"features"`
}

type DatabaseConfig struct {
	Host     string `yaml:"host" env:"DB_HOST"`
	Port     int    `yaml:"port" env:"DB_PORT"`
	Username string `yaml:"username" env:"DB_USER"`
	Password string `yaml:"password" env:"DB_PASSWORD"`
	Name     string `yaml:"name" env:"DB_NAME"`
	Enabled  bool   `yaml:"enabled" env:"DB_ENABLED"`
}

type RedisConfig struct {
	Host     string `yaml:"host" env:"REDIS_HOST"`
	Port     int    `yaml:"port" env:"REDIS_PORT"`
	Password string `yaml:"password" env:"REDIS_PASSWORD"`
	Enabled  bool   `yaml:"enabled" env:"REDIS_ENABLED"`
}

type FeaturesConfig struct {
	FeatureA bool `yaml:"feature_a" env:"FEATURE_A"`
	FeatureB bool `yaml:"feature_b" env:"FEATURE_B"`
}

func Load() (*Config, error) {
	// Default configuration
	cfg := &Config{
		AppName:     "Config Service",
		Environment: "development",
		Port:        "8080",
		LogLevel:    "info",
		Database: DatabaseConfig{
			Host:     "localhost",
			Port:     3306,
			Username: "root",
			Password: "",
			Name:     "app_db",
			Enabled:  false,
		},
		Redis: RedisConfig{
			Host:     "localhost",
			Port:     6379,
			Password: "",
			Enabled:  false,
		},
		Features: FeaturesConfig{
			FeatureA: false,
			FeatureB: false,
		},
	}

	// Load from config file if exists
	configFile := getEnv("CONFIG_FILE", "config.yaml")
	if fileExists(configFile) {
		if err := loadFromFile(configFile, cfg); err != nil {
			return nil, fmt.Errorf("failed to load config file: %w", err)
		}
	}

	// Override with environment variables
	loadFromEnv(cfg)

	// Validate configuration
	if err := validate(cfg); err != nil {
		return nil, fmt.Errorf("configuration validation failed: %w", err)
	}

	return cfg, nil
}

func loadFromFile(filename string, cfg *Config) error {
	data, err := os.ReadFile(filename)
	if err != nil {
		return err
	}

	if err := yaml.Unmarshal(data, cfg); err != nil {
		return err
	}

	return nil
}

func loadFromEnv(cfg *Config) {
	// App configuration
	if val := os.Getenv("APP_NAME"); val != "" {
		cfg.AppName = val
	}
	if val := os.Getenv("ENVIRONMENT"); val != "" {
		cfg.Environment = val
	}
	if val := os.Getenv("PORT"); val != "" {
		cfg.Port = val
	}
	if val := os.Getenv("LOG_LEVEL"); val != "" {
		cfg.LogLevel = val
	}

	// Database configuration
	if val := os.Getenv("DB_HOST"); val != "" {
		cfg.Database.Host = val
	}
	if val := os.Getenv("DB_PORT"); val != "" {
		if port, err := strconv.Atoi(val); err == nil {
			cfg.Database.Port = port
		}
	}
	if val := os.Getenv("DB_USER"); val != "" {
		cfg.Database.Username = val
	}
	if val := os.Getenv("DB_PASSWORD"); val != "" {
		cfg.Database.Password = val
	}
	if val := os.Getenv("DB_NAME"); val != "" {
		cfg.Database.Name = val
	}
	if val := os.Getenv("DB_ENABLED"); val != "" {
		if enabled, err := strconv.ParseBool(val); err == nil {
			cfg.Database.Enabled = enabled
		}
	}

	// Redis configuration
	if val := os.Getenv("REDIS_HOST"); val != "" {
		cfg.Redis.Host = val
	}
	if val := os.Getenv("REDIS_PORT"); val != "" {
		if port, err := strconv.Atoi(val); err == nil {
			cfg.Redis.Port = port
		}
	}
	if val := os.Getenv("REDIS_PASSWORD"); val != "" {
		cfg.Redis.Password = val
	}
	if val := os.Getenv("REDIS_ENABLED"); val != "" {
		if enabled, err := strconv.ParseBool(val); err == nil {
			cfg.Redis.Enabled = enabled
		}
	}

	// Features configuration
	if val := os.Getenv("FEATURE_A"); val != "" {
		if enabled, err := strconv.ParseBool(val); err == nil {
			cfg.Features.FeatureA = enabled
		}
	}
	if val := os.Getenv("FEATURE_B"); val != "" {
		if enabled, err := strconv.ParseBool(val); err == nil {
			cfg.Features.FeatureB = enabled
		}
	}
}

func validate(cfg *Config) error {
	if cfg.Port == "" {
		return fmt.Errorf("port is required")
	}
	if cfg.AppName == "" {
		return fmt.Errorf("app_name is required")
	}
	return nil
}

func getEnv(key, defaultValue string) string {
	if value := os.Getenv(key); value != "" {
		return value
	}
	return defaultValue
}

func fileExists(filename string) bool {
	_, err := os.Stat(filename)
	return !os.IsNotExist(err)
}
