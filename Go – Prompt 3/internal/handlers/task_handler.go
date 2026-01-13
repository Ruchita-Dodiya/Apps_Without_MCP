package handlers

import (
	"encoding/json"
	"net/http"
	"time"

	"github.com/example/task-processor/internal/models"
	"github.com/example/task-processor/internal/service"
	"github.com/gorilla/mux"
	"github.com/sirupsen/logrus"
)

type TaskHandler struct {
	taskProcessor *service.TaskProcessor
	logger        *logrus.Logger
}

func NewTaskHandler(taskProcessor *service.TaskProcessor, logger *logrus.Logger) *TaskHandler {
	return &TaskHandler{
		taskProcessor: taskProcessor,
		logger:        logger,
	}
}

func (h *TaskHandler) SubmitTask(w http.ResponseWriter, r *http.Request) {
	var req models.TaskRequest
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, "Invalid request body", http.StatusBadRequest)
		return
	}

	if req.Type == "" {
		http.Error(w, "Task type is required", http.StatusBadRequest)
		return
	}

	task, err := h.taskProcessor.SubmitTask(req.Type, req.Data)
	if err != nil {
		http.Error(w, err.Error(), http.StatusServiceUnavailable)
		return
	}

	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(http.StatusAccepted)
	json.NewEncoder(w).Encode(task)
}

func (h *TaskHandler) GetTask(w http.ResponseWriter, r *http.Request) {
	vars := mux.Vars(r)
	id := vars["id"]

	task, err := h.taskProcessor.GetTask(id)
	if err != nil {
		http.Error(w, err.Error(), http.StatusNotFound)
		return
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(task)
}

func (h *TaskHandler) GetTasks(w http.ResponseWriter, r *http.Request) {
	tasks := h.taskProcessor.GetAllTasks()

	// Filter by status if provided
	if status := r.URL.Query().Get("status"); status != "" {
		filtered := make([]*models.Task, 0)
		for _, task := range tasks {
			if string(task.Status) == status {
				filtered = append(filtered, task)
			}
		}
		tasks = filtered
	}

	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(tasks)
}

func (h *TaskHandler) CancelTask(w http.ResponseWriter, r *http.Request) {
	vars := mux.Vars(r)
	id := vars["id"]

	if err := h.taskProcessor.CancelTask(id); err != nil {
		if err.Error() == "task not found" {
			http.Error(w, err.Error(), http.StatusNotFound)
		} else {
			http.Error(w, err.Error(), http.StatusBadRequest)
		}
		return
	}

	task, _ := h.taskProcessor.GetTask(id)
	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(task)
}
