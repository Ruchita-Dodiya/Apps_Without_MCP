package service

import (
	"context"
	"errors"
	"fmt"
	"sync"
	"time"

	"github.com/example/task-processor/internal/config"
	"github.com/example/task-processor/internal/models"
	"github.com/google/uuid"
	"github.com/sirupsen/logrus"
)

type TaskProcessor struct {
	config      *config.Config
	logger      *logrus.Logger
	taskQueue   chan *models.Task
	tasks       map[string]*models.Task
	tasksMu     sync.RWMutex
	workerWg    sync.WaitGroup
}

func NewTaskProcessor(cfg *config.Config, logger *logrus.Logger) *TaskProcessor {
	return &TaskProcessor{
		config:    cfg,
		logger:    logger,
		taskQueue: make(chan *models.Task, cfg.TaskQueueSize),
		tasks:     make(map[string]*models.Task),
	}
}

func (tp *TaskProcessor) SubmitTask(taskType string, data map[string]interface{}) (*models.Task, error) {
	task := &models.Task{
		ID:        uuid.New().String(),
		Type:      taskType,
		Status:    models.TaskStatusPending,
		Data:      data,
		Progress:  0,
		CreatedAt: time.Now(),
	}

	// Store task
	tp.tasksMu.Lock()
	tp.tasks[task.ID] = task
	tp.tasksMu.Unlock()

	// Submit to queue
	select {
	case tp.taskQueue <- task:
		tp.logger.WithFields(logrus.Fields{
			"task_id":   task.ID,
			"task_type": task.Type,
		}).Info("Task submitted")
		return task, nil
	default:
		tp.tasksMu.Lock()
		delete(tp.tasks, task.ID)
		tp.tasksMu.Unlock()
		return nil, errors.New("task queue is full")
	}
}

func (tp *TaskProcessor) GetTask(id string) (*models.Task, error) {
	tp.tasksMu.RLock()
	defer tp.tasksMu.RUnlock()

	task, exists := tp.tasks[id]
	if !exists {
		return nil, errors.New("task not found")
	}

	return task, nil
}

func (tp *TaskProcessor) GetAllTasks() []*models.Task {
	tp.tasksMu.RLock()
	defer tp.tasksMu.RUnlock()

	tasks := make([]*models.Task, 0, len(tp.tasks))
	for _, task := range tp.tasks {
		tasks = append(tasks, task)
	}

	return tasks
}

func (tp *TaskProcessor) CancelTask(id string) error {
	tp.tasksMu.Lock()
	defer tp.tasksMu.Unlock()

	task, exists := tp.tasks[id]
	if !exists {
		return errors.New("task not found")
	}

	if task.Status == models.TaskStatusCompleted || task.Status == models.TaskStatusFailed {
		return errors.New("cannot cancel completed or failed task")
	}

	if task.Status == models.TaskStatusCancelled {
		return errors.New("task already cancelled")
	}

	task.Status = models.TaskStatusCancelled
	now := time.Now()
	task.CompletedAt = &now

	tp.logger.WithField("task_id", id).Info("Task cancelled")
	return nil
}

func (tp *TaskProcessor) StartWorkers(ctx context.Context, workerCount int) {
	for i := 0; i < workerCount; i++ {
		tp.workerWg.Add(1)
		go tp.worker(ctx, i)
	}

	tp.logger.WithField("worker_count", workerCount).Info("Started worker pool")
}

func (tp *TaskProcessor) worker(ctx context.Context, workerID int) {
	defer tp.workerWg.Done()

	for {
		select {
		case <-ctx.Done():
			tp.logger.WithField("worker_id", workerID).Info("Worker stopped")
			return
		case task := <-tp.taskQueue:
			tp.processTask(ctx, task, workerID)
		}
	}
}

func (tp *TaskProcessor) processTask(ctx context.Context, task *models.Task, workerID int) {
	// Update status to processing
	tp.tasksMu.Lock()
	task.Status = models.TaskStatusProcessing
	now := time.Now()
	task.StartedAt = &now
	tp.tasksMu.Unlock()

	tp.logger.WithFields(logrus.Fields{
		"task_id":   task.ID,
		"task_type": task.Type,
		"worker_id": workerID,
	}).Info("Processing task started")

	// Create context with timeout
	taskCtx, cancel := context.WithTimeout(ctx, tp.config.TaskTimeout)
	defer cancel()

	// Process task based on type
	var err error
	var result map[string]interface{}

	switch task.Type {
	case "data_processing":
		result, err = tp.processDataProcessing(taskCtx, task)
	case "email_sending":
		result, err = tp.processEmailSending(taskCtx, task)
	case "file_upload":
		result, err = tp.processFileUpload(taskCtx, task)
	case "calculation":
		result, err = tp.processCalculation(taskCtx, task)
	default:
		err = fmt.Errorf("unknown task type: %s", task.Type)
	}

	// Update task status
	tp.tasksMu.Lock()
	defer tp.tasksMu.Unlock()

	completedAt := time.Now()
	task.CompletedAt = &completedAt

	if err != nil {
		task.Status = models.TaskStatusFailed
		task.Error = err.Error()
		tp.logger.WithFields(logrus.Fields{
			"task_id":   task.ID,
			"task_type": task.Type,
			"error":     err.Error(),
		}).Error("Task processing failed")
	} else {
		task.Status = models.TaskStatusCompleted
		task.Result = result
		task.Progress = 100
		tp.logger.WithFields(logrus.Fields{
			"task_id":   task.ID,
			"task_type": task.Type,
		}).Info("Task processing completed")
	}
}

func (tp *TaskProcessor) processDataProcessing(ctx context.Context, task *models.Task) (map[string]interface{}, error) {
	// Simulate data processing
	items, ok := task.Data["items"].(float64)
	if !ok {
		return nil, errors.New("items count not provided")
	}

	count := int(items)
	for i := 0; i < count; i++ {
		select {
		case <-ctx.Done():
			return nil, ctx.Err()
		default:
			// Simulate work
			time.Sleep(100 * time.Millisecond)
			
			// Update progress
			tp.tasksMu.Lock()
			task.Progress = int((float64(i+1) / float64(count)) * 100)
			tp.tasksMu.Unlock()
		}
	}

	return map[string]interface{}{
		"processed_items": count,
		"message":        "Data processing completed",
	}, nil
}

func (tp *TaskProcessor) processEmailSending(ctx context.Context, task *models.Task) (map[string]interface{}, error) {
	// Simulate email sending
	time.Sleep(2 * time.Second)

	to, _ := task.Data["to"].(string)
	if to == "" {
		return nil, errors.New("recipient email not provided")
	}

	select {
	case <-ctx.Done():
		return nil, ctx.Err()
	default:
		tp.tasksMu.Lock()
		task.Progress = 100
		tp.tasksMu.Unlock()

		return map[string]interface{}{
			"to":      to,
			"status":  "sent",
			"message": "Email sent successfully",
		}, nil
	}
}

func (tp *TaskProcessor) processFileUpload(ctx context.Context, task *models.Task) (map[string]interface{}, error) {
	// Simulate file upload
	filename, _ := task.Data["filename"].(string)
	if filename == "" {
		return nil, errors.New("filename not provided")
	}

	// Simulate upload progress
	for i := 0; i <= 100; i += 10 {
		select {
		case <-ctx.Done():
			return nil, ctx.Err()
		default:
			time.Sleep(200 * time.Millisecond)
			tp.tasksMu.Lock()
			task.Progress = i
			tp.tasksMu.Unlock()
		}
	}

	return map[string]interface{}{
		"filename": filename,
		"size":     task.Data["size"],
		"status":   "uploaded",
		"message":  "File uploaded successfully",
	}, nil
}

func (tp *TaskProcessor) processCalculation(ctx context.Context, task *models.Task) (map[string]interface{}, error) {
	// Simulate calculation
	numbers, ok := task.Data["numbers"].([]interface{})
	if !ok {
		return nil, errors.New("numbers array not provided")
	}

	sum := 0.0
	for _, num := range numbers {
		select {
		case <-ctx.Done():
			return nil, ctx.Err()
		default:
			if n, ok := num.(float64); ok {
				sum += n
			}
		}
	}

	// Simulate processing time
	time.Sleep(1 * time.Second)

	tp.tasksMu.Lock()
	task.Progress = 100
	tp.tasksMu.Unlock()

	return map[string]interface{}{
		"sum":     sum,
		"count":   len(numbers),
		"average": sum / float64(len(numbers)),
		"message": "Calculation completed",
	}, nil
}

func (tp *TaskProcessor) WaitForShutdown() {
	tp.workerWg.Wait()
}
