package handlers

import (
	"encoding/json"
	"net/http"
	"strconv"
	"time"

	"github.com/example/rate-limiter/internal/models"
	"github.com/gorilla/mux"
	"github.com/sirupsen/logrus"
)

type APIHandler struct {
	logger *logrus.Logger
	// In-memory storage for demo purposes
	users map[int]*models.User
	nextID int
}

func NewAPIHandler(logger *logrus.Logger) *APIHandler {
	return &APIHandler{
		logger: logger,
		users:  make(map[int]*models.User),
		nextID: 1,
	}
}

func (h *APIHandler) GetUsers(w http.ResponseWriter, r *http.Request) {
	users := make([]*models.User, 0, len(h.users))
	for _, user := range h.users {
		users = append(users, user)
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(users)
}

func (h *APIHandler) GetUser(w http.ResponseWriter, r *http.Request) {
	vars := mux.Vars(r)
	id, err := strconv.Atoi(vars["id"])
	if err != nil {
		http.Error(w, "Invalid user ID", http.StatusBadRequest)
		return
	}

	user, exists := h.users[id]
	if !exists {
		http.Error(w, "User not found", http.StatusNotFound)
		return
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(user)
}

func (h *APIHandler) CreateUser(w http.ResponseWriter, r *http.Request) {
	var user models.User
	if err := json.NewDecoder(r.Body).Decode(&user); err != nil {
		http.Error(w, "Invalid request body", http.StatusBadRequest)
		return
	}

	user.ID = h.nextID
	user.CreatedAt = time.Now()
	h.nextID++

	h.users[user.ID] = &user

	h.logger.WithField("user_id", user.ID).Info("User created")

	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(http.StatusCreated)
	json.NewEncoder(w).Encode(user)
}

func (h *APIHandler) UpdateUser(w http.ResponseWriter, r *http.Request) {
	vars := mux.Vars(r)
	id, err := strconv.Atoi(vars["id"])
	if err != nil {
		http.Error(w, "Invalid user ID", http.StatusBadRequest)
		return
	}

	user, exists := h.users[id]
	if !exists {
		http.Error(w, "User not found", http.StatusNotFound)
		return
	}

	var updatedUser models.User
	if err := json.NewDecoder(r.Body).Decode(&updatedUser); err != nil {
		http.Error(w, "Invalid request body", http.StatusBadRequest)
		return
	}

	user.Name = updatedUser.Name
	user.Email = updatedUser.Email
	user.UpdatedAt = time.Now()

	h.logger.WithField("user_id", id).Info("User updated")

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(user)
}

func (h *APIHandler) DeleteUser(w http.ResponseWriter, r *http.Request) {
	vars := mux.Vars(r)
	id, err := strconv.Atoi(vars["id"])
	if err != nil {
		http.Error(w, "Invalid user ID", http.StatusBadRequest)
		return
	}

	if _, exists := h.users[id]; !exists {
		http.Error(w, "User not found", http.StatusNotFound)
		return
	}

	delete(h.users, id)

	h.logger.WithField("user_id", id).Info("User deleted")

	w.WriteHeader(http.StatusNoContent)
}
