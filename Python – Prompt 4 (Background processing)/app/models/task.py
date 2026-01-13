"""Task model for tracking background tasks."""
from sqlalchemy import Column, Integer, String, Text, DateTime, Enum as SQLEnum
from sqlalchemy.sql import func
from enum import Enum
from app.models.database import Base


class TaskStatus(str, Enum):
    """Task status enumeration."""
    PENDING = "PENDING"
    STARTED = "STARTED"
    SUCCESS = "SUCCESS"
    FAILURE = "FAILURE"
    RETRY = "RETRY"
    REVOKED = "REVOKED"


class Task(Base):
    """Task model for tracking background task execution."""
    
    __tablename__ = "tasks"
    
    id = Column(Integer, primary_key=True, index=True)
    task_id = Column(String, unique=True, index=True, nullable=False)  # Celery task ID
    task_name = Column(String, nullable=False, index=True)
    status = Column(SQLEnum(TaskStatus), default=TaskStatus.PENDING, index=True)
    result = Column(Text, nullable=True)  # JSON string of task result
    error = Column(Text, nullable=True)  # Error message if failed
    progress = Column(Integer, default=0)  # Progress percentage (0-100)
    metadata = Column(Text, nullable=True)  # JSON string of additional metadata
    created_at = Column(DateTime(timezone=True), server_default=func.now(), index=True)
    started_at = Column(DateTime(timezone=True), nullable=True)
    completed_at = Column(DateTime(timezone=True), nullable=True)
    retries = Column(Integer, default=0)
