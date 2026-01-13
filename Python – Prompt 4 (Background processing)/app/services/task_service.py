"""Task service for managing background tasks."""
from typing import List, Optional, Dict, Any
from sqlalchemy.orm import Session
from sqlalchemy import desc
from fastapi import HTTPException, status
from celery.result import AsyncResult
from app.celery_app import celery_app
from app.models.task import Task as TaskModel, TaskStatus
from app.utils.logger import logger


class TaskService:
    """Service for managing background tasks."""
    
    @staticmethod
    def create_task_record(
        db: Session,
        task_id: str,
        task_name: str,
        metadata: Optional[Dict[str, Any]] = None
    ) -> TaskModel:
        """Create a task record in the database.
        
        Args:
            db: Database session
            task_id: Celery task ID
            task_name: Name of the task
            metadata: Optional metadata dictionary
            
        Returns:
            Created task record
        """
        import json
        
        task = TaskModel(
            task_id=task_id,
            task_name=task_name,
            status=TaskStatus.PENDING,
            metadata=json.dumps(metadata) if metadata else None
        )
        db.add(task)
        db.commit()
        db.refresh(task)
        
        logger.info(f"Task record created: {task_id} ({task_name})")
        return task
    
    @staticmethod
    def get_task(db: Session, task_id: str) -> TaskModel:
        """Get a task by ID.
        
        Args:
            db: Database session
            task_id: Task ID
            
        Returns:
            Task record
            
        Raises:
            HTTPException: If task not found
        """
        task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
        if not task:
            logger.warning(f"Task not found: {task_id}")
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail="Task not found"
            )
        return task
    
    @staticmethod
    def get_task_status(db: Session, task_id: str) -> Dict[str, Any]:
        """Get task status from both database and Celery.
        
        Args:
            db: Database session
            task_id: Task ID
            
        Returns:
            Task status information
        """
        # Get from database
        task = TaskService.get_task(db, task_id)
        
        # Get from Celery
        celery_result = AsyncResult(task_id, app=celery_app)
        
        status_info = {
            "task_id": task_id,
            "task_name": task.task_name,
            "status": task.status.value,
            "progress": task.progress,
            "created_at": task.created_at.isoformat() if task.created_at else None,
            "started_at": task.started_at.isoformat() if task.started_at else None,
            "completed_at": task.completed_at.isoformat() if task.completed_at else None,
            "retries": task.retries,
            "celery_state": celery_result.state,
            "ready": celery_result.ready(),
            "successful": celery_result.successful() if celery_result.ready() else None,
        }
        
        # Add result if available
        if task.result:
            import json
            try:
                status_info["result"] = json.loads(task.result)
            except:
                status_info["result"] = task.result
        
        # Add error if available
        if task.error:
            status_info["error"] = task.error
        
        # Add metadata if available
        if task.metadata:
            import json
            try:
                status_info["metadata"] = json.loads(task.metadata)
            except:
                status_info["metadata"] = task.metadata
        
        # Add Celery result if ready
        if celery_result.ready():
            try:
                status_info["celery_result"] = celery_result.result
            except Exception as e:
                logger.warning(f"Error getting Celery result: {str(e)}")
        
        return status_info
    
    @staticmethod
    def list_tasks(
        db: Session,
        skip: int = 0,
        limit: int = 100,
        status_filter: Optional[TaskStatus] = None,
        task_name: Optional[str] = None
    ) -> tuple[List[TaskModel], int]:
        """List tasks with optional filtering.
        
        Args:
            db: Database session
            skip: Number of tasks to skip
            limit: Maximum number of tasks to return
            status_filter: Optional status filter
            task_name: Optional task name filter
            
        Returns:
            Tuple of (list of tasks, total count)
        """
        query = db.query(TaskModel)
        
        if status_filter:
            query = query.filter(TaskModel.status == status_filter)
        
        if task_name:
            query = query.filter(TaskModel.task_name == task_name)
        
        total = query.count()
        tasks = query.order_by(desc(TaskModel.created_at)).offset(skip).limit(limit).all()
        
        logger.debug(f"Retrieved {len(tasks)} tasks (total: {total})")
        return tasks, total
    
    @staticmethod
    def cancel_task(db: Session, task_id: str) -> Dict[str, Any]:
        """Cancel a task.
        
        Args:
            db: Database session
            task_id: Task ID
            
        Returns:
            Cancellation result
            
        Raises:
            HTTPException: If task not found or cannot be cancelled
        """
        task = TaskService.get_task(db, task_id)
        
        # Check if task can be cancelled
        if task.status in [TaskStatus.SUCCESS, TaskStatus.FAILURE]:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Cannot cancel a completed task"
            )
        
        # Revoke task in Celery
        celery_app.control.revoke(task_id, terminate=True)
        
        # Update task status
        task.status = TaskStatus.REVOKED
        from datetime import datetime
        task.completed_at = datetime.utcnow()
        db.commit()
        
        logger.info(f"Task {task_id} cancelled")
        
        return {
            "task_id": task_id,
            "status": "cancelled",
            "message": "Task cancelled successfully"
        }
    
    @staticmethod
    def retry_task(db: Session, task_id: str) -> Dict[str, Any]:
        """Retry a failed task.
        
        Args:
            db: Database session
            task_id: Task ID
            
        Returns:
            Retry result
            
        Raises:
            HTTPException: If task not found or cannot be retried
        """
        task = TaskService.get_task(db, task_id)
        
        if task.status != TaskStatus.FAILURE:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Can only retry failed tasks"
            )
        
        # Get Celery result
        celery_result = AsyncResult(task_id, app=celery_app)
        
        # Retry the task
        celery_result.retry()
        
        # Update task status
        task.status = TaskStatus.PENDING
        task.error = None
        task.retries = (task.retries or 0) + 1
        db.commit()
        
        logger.info(f"Task {task_id} retried")
        
        return {
            "task_id": task_id,
            "status": "retrying",
            "message": "Task retry initiated"
        }
