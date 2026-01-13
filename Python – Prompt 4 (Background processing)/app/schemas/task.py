"""Task Pydantic schemas for request/response validation."""
from typing import Optional, Dict, Any, List
from datetime import datetime
from pydantic import BaseModel, Field, ConfigDict
from app.models.task import TaskStatus


class TaskCreateRequest(BaseModel):
    """Schema for creating a task."""
    task_name: str = Field(..., description="Name of the task to execute")
    parameters: Optional[Dict[str, Any]] = Field(None, description="Task parameters")


class ProcessDataRequest(BaseModel):
    """Schema for process_data task."""
    data: Dict[str, Any] = Field(..., description="Data to process")
    delay: int = Field(0, ge=0, le=300, description="Processing delay in seconds")


class SendEmailRequest(BaseModel):
    """Schema for send_email task."""
    to: str = Field(..., description="Recipient email address")
    subject: str = Field(..., description="Email subject")
    body: str = Field(..., description="Email body")


class GenerateReportRequest(BaseModel):
    """Schema for generate_report task."""
    report_type: str = Field(..., description="Type of report to generate")
    filters: Optional[Dict[str, Any]] = Field(None, description="Report filters")


class CleanupRequest(BaseModel):
    """Schema for cleanup_old_data task."""
    days: int = Field(30, ge=1, le=365, description="Number of days of data to keep")


class TaskResponse(BaseModel):
    """Schema for task response."""
    task_id: str
    task_name: str
    status: str
    message: str = "Task created successfully"
    
    model_config = ConfigDict(from_attributes=True)


class TaskStatusResponse(BaseModel):
    """Schema for task status response."""
    task_id: str
    task_name: str
    status: str
    progress: int
    created_at: Optional[str] = None
    started_at: Optional[str] = None
    completed_at: Optional[str] = None
    retries: int
    celery_state: str
    ready: bool
    successful: Optional[bool] = None
    result: Optional[Any] = None
    error: Optional[str] = None
    metadata: Optional[Dict[str, Any]] = None
    celery_result: Optional[Any] = None


class TaskListResponse(BaseModel):
    """Schema for task list response."""
    tasks: List[TaskStatusResponse]
    total: int
    page: int = 1
    page_size: int = 100


class TaskCancelResponse(BaseModel):
    """Schema for task cancellation response."""
    task_id: str
    status: str
    message: str


class TaskRetryResponse(BaseModel):
    """Schema for task retry response."""
    task_id: str
    status: str
    message: str
