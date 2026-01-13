package handlers

import (
	"encoding/json"
	"net/http"
	"strconv"

	"github.com/example/session-manager/internal/middleware"
	"github.com/example/session-manager/internal/service"
	"github.com/gorilla/mux"
	"github.com/sirupsen/logrus"
)

type SessionHandler struct {
	sessionService *service.SessionService
	logger         *logrus.Logger
}

func NewSessionHandler(sessionService *service.SessionService, logger *logrus.Logger) *SessionHandler {
	return &SessionHandler{
		sessionService: sessionService,
		logger:         logger,
	}
}

func (h *SessionHandler) GetSessions(w http.ResponseWriter, r *http.Request) {
	userID, ok := r.Context().Value(middleware.UserIDKey()).(uint)
	if !ok {
		http.Error(w, "User ID not found in context", http.StatusInternalServerError)
		return
	}

	sessions, err := h.sessionService.GetUserSessions(userID)
	if err != nil {
		http.Error(w, "Failed to get sessions", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(sessions)
}

func (h *SessionHandler) GetSession(w http.ResponseWriter, r *http.Request) {
	vars := mux.Vars(r)
	id, err := strconv.ParseUint(vars["id"], 10, 32)
	if err != nil {
		http.Error(w, "Invalid session ID", http.StatusBadRequest)
		return
	}

	session, err := h.sessionService.GetSessionByID(uint(id))
	if err != nil {
		http.Error(w, "Session not found", http.StatusNotFound)
		return
	}

	// Verify ownership
	userID, ok := r.Context().Value(middleware.UserIDKey()).(uint)
	if !ok {
		http.Error(w, "User ID not found in context", http.StatusInternalServerError)
		return
	}
	if session.UserID != userID {
		http.Error(w, "Unauthorized", http.StatusForbidden)
		return
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(session)
}

func (h *SessionHandler) GetCurrentSession(w http.ResponseWriter, r *http.Request) {
	sessionID, ok := r.Context().Value(middleware.SessionIDKey()).(uint)
	if !ok {
		http.Error(w, "Session ID not found in context", http.StatusInternalServerError)
		return
	}

	session, err := h.sessionService.GetSessionByID(sessionID)
	if err != nil {
		http.Error(w, "Session not found", http.StatusNotFound)
		return
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(session)
}

func (h *SessionHandler) DeleteSession(w http.ResponseWriter, r *http.Request) {
	vars := mux.Vars(r)
	id, err := strconv.ParseUint(vars["id"], 10, 32)
	if err != nil {
		http.Error(w, "Invalid session ID", http.StatusBadRequest)
		return
	}

	// Verify ownership
	userID, ok := r.Context().Value(middleware.UserIDKey()).(uint)
	if !ok {
		http.Error(w, "User ID not found in context", http.StatusInternalServerError)
		return
	}
	session, err := h.sessionService.GetSessionByID(uint(id))
	if err != nil {
		http.Error(w, "Session not found", http.StatusNotFound)
		return
	}

	if session.UserID != userID {
		http.Error(w, "Unauthorized", http.StatusForbidden)
		return
	}

	if err := h.sessionService.DeleteSession(uint(id)); err != nil {
		http.Error(w, "Failed to delete session", http.StatusInternalServerError)
		return
	}

	w.WriteHeader(http.StatusNoContent)
}

func (h *SessionHandler) Logout(w http.ResponseWriter, r *http.Request) {
	sessionID, ok := r.Context().Value(middleware.SessionIDKey()).(uint)
	if !ok {
		http.Error(w, "Session ID not found in context", http.StatusInternalServerError)
		return
	}

	if err := h.sessionService.DeleteSession(sessionID); err != nil {
		http.Error(w, "Failed to logout", http.StatusInternalServerError)
		return
	}

	w.WriteHeader(http.StatusNoContent)
}
