"""Background task definitions."""
import time
import json
from typing import Dict, Any, Optional
from celery import Task
from sqlalchemy.orm import Session
from app.celery_app import celery_app
from app.models.database import SessionLocal
from app.models.task import Task as TaskModel, TaskStatus
from app.utils.logger import logger


class DatabaseTask(Task):
    """Custom task class that updates database on task events."""
    
    def on_success(self, retval, task_id, args, kwargs):
        """Called when task succeeds."""
        db = SessionLocal()
        try:
            task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
            if task:
                task.status = TaskStatus.SUCCESS
                task.result = json.dumps(retval) if isinstance(retval, (dict, list)) else str(retval)
                task.progress = 100
                from datetime import datetime
                task.completed_at = datetime.utcnow()
                db.commit()
                logger.info(f"Task {task_id} completed successfully")
        except Exception as e:
            logger.error(f"Error updating task status on success: {str(e)}")
            db.rollback()
        finally:
            db.close()
    
    def on_failure(self, exc, task_id, args, kwargs, einfo):
        """Called when task fails."""
        db = SessionLocal()
        try:
            task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
            if task:
                task.status = TaskStatus.FAILURE
                task.error = str(exc)
                task.retries = task.retries + 1 if task.retries else 1
                from datetime import datetime
                task.completed_at = datetime.utcnow()
                db.commit()
                logger.error(f"Task {task_id} failed: {str(exc)}")
        except Exception as e:
            logger.error(f"Error updating task status on failure: {str(e)}")
            db.rollback()
        finally:
            db.close()
    
    def on_retry(self, exc, task_id, args, kwargs, einfo):
        """Called when task is retried."""
        db = SessionLocal()
        try:
            task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
            if task:
                task.status = TaskStatus.RETRY
                task.retries = task.retries + 1 if task.retries else 1
                db.commit()
                logger.warning(f"Task {task_id} retrying (attempt {task.retries})")
        except Exception as e:
            logger.error(f"Error updating task status on retry: {str(e)}")
            db.rollback()
        finally:
            db.close()


@celery_app.task(bind=True, base=DatabaseTask, name="process_data")
def process_data_task(self, data: Dict[str, Any], delay: int = 0) -> Dict[str, Any]:
    """Process data in the background.
    
    Args:
        self: Task instance
        data: Data to process
        delay: Optional delay in seconds to simulate processing time
        
    Returns:
        Processed data result
    """
    task_id = self.request.id
    logger.info(f"Starting process_data task {task_id} with data: {data}")
    
    # Update task status to STARTED
    db = SessionLocal()
    try:
        task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
        if task:
            task.status = TaskStatus.STARTED
            from datetime import datetime
            task.started_at = datetime.utcnow()
            db.commit()
    except Exception as e:
        logger.error(f"Error updating task status: {str(e)}")
    finally:
        db.close()
    
    try:
        # Simulate processing with progress updates
        if delay > 0:
            steps = 10
            for i in range(steps):
                time.sleep(delay / steps)
                progress = int((i + 1) * 100 / steps)
                
                # Update progress
                db = SessionLocal()
                try:
                    task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
                    if task:
                        task.progress = progress
                        db.commit()
                finally:
                    db.close()
                
                # Update task state
                self.update_state(state="PROGRESS", meta={"progress": progress})
        else:
            # Update progress to 100 immediately
            db = SessionLocal()
            try:
                task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
                if task:
                    task.progress = 100
                    db.commit()
            finally:
                db.close()
        
        # Process the data (example processing)
        result = {
            "processed": True,
            "input_data": data,
            "output": {
                "items_processed": len(data.get("items", [])),
                "timestamp": time.time()
            }
        }
        
        logger.info(f"Task {task_id} completed successfully")
        return result
        
    except Exception as e:
        logger.error(f"Task {task_id} failed with error: {str(e)}", exc_info=True)
        raise


@celery_app.task(bind=True, base=DatabaseTask, name="send_email")
def send_email_task(self, to: str, subject: str, body: str) -> Dict[str, Any]:
    """Send an email in the background.
    
    Args:
        self: Task instance
        to: Recipient email address
        subject: Email subject
        body: Email body
        
    Returns:
        Email sending result
    """
    task_id = self.request.id
    logger.info(f"Starting send_email task {task_id} to {to}")
    
    # Update task status to STARTED
    db = SessionLocal()
    try:
        task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
        if task:
            task.status = TaskStatus.STARTED
            from datetime import datetime
            task.started_at = datetime.utcnow()
            db.commit()
    finally:
        db.close()
    
    try:
        # Simulate email sending
        time.sleep(2)
        
        # Update progress
        db = SessionLocal()
        try:
            task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
            if task:
                task.progress = 100
                db.commit()
        finally:
            db.close()
        
        result = {
            "sent": True,
            "to": to,
            "subject": subject,
            "message": "Email sent successfully"
        }
        
        logger.info(f"Email task {task_id} completed successfully")
        return result
        
    except Exception as e:
        logger.error(f"Email task {task_id} failed: {str(e)}", exc_info=True)
        raise


@celery_app.task(bind=True, base=DatabaseTask, name="generate_report", max_retries=3)
def generate_report_task(self, report_type: str, filters: Optional[Dict[str, Any]] = None) -> Dict[str, Any]:
    """Generate a report in the background.
    
    Args:
        self: Task instance
        report_type: Type of report to generate
        filters: Optional filters for the report
        
    Returns:
        Generated report data
    """
    task_id = self.request.id
    logger.info(f"Starting generate_report task {task_id} for type: {report_type}")
    
    # Update task status to STARTED
    db = SessionLocal()
    try:
        task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
        if task:
            task.status = TaskStatus.STARTED
            from datetime import datetime
            task.started_at = datetime.utcnow()
            db.commit()
    finally:
        db.close()
    
    try:
        # Simulate report generation with progress updates
        steps = 5
        for i in range(steps):
            time.sleep(1)
            progress = int((i + 1) * 100 / steps)
            
            # Update progress
            db = SessionLocal()
            try:
                task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
                if task:
                    task.progress = progress
                    db.commit()
            finally:
                db.close()
            
            self.update_state(state="PROGRESS", meta={"progress": progress, "step": i + 1})
        
        result = {
            "report_type": report_type,
            "filters": filters or {},
            "data": {
                "total_records": 100,
                "generated_at": time.time()
            },
            "status": "completed"
        }
        
        logger.info(f"Report generation task {task_id} completed successfully")
        return result
        
    except Exception as e:
        logger.error(f"Report generation task {task_id} failed: {str(e)}", exc_info=True)
        # Retry on failure
        raise self.retry(exc=e, countdown=60)


@celery_app.task(bind=True, base=DatabaseTask, name="cleanup_old_data")
def cleanup_old_data_task(self, days: int = 30) -> Dict[str, Any]:
    """Clean up old data in the background.
    
    Args:
        self: Task instance
        days: Number of days of data to keep
        
    Returns:
        Cleanup result
    """
    task_id = self.request.id
    logger.info(f"Starting cleanup_old_data task {task_id} for {days} days")
    
    # Update task status to STARTED
    db = SessionLocal()
    try:
        task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
        if task:
            task.status = TaskStatus.STARTED
            from datetime import datetime
            task.started_at = datetime.utcnow()
            db.commit()
    finally:
        db.close()
    
    try:
        # Simulate cleanup process
        items_deleted = 0
        steps = 10
        
        for i in range(steps):
            time.sleep(0.5)
            items_deleted += 10
            progress = int((i + 1) * 100 / steps)
            
            # Update progress
            db = SessionLocal()
            try:
                task = db.query(TaskModel).filter(TaskModel.task_id == task_id).first()
                if task:
                    task.progress = progress
                    db.commit()
            finally:
                db.close()
            
            self.update_state(
                state="PROGRESS",
                meta={"progress": progress, "items_deleted": items_deleted}
            )
        
        result = {
            "days": days,
            "items_deleted": items_deleted,
            "status": "completed"
        }
        
        logger.info(f"Cleanup task {task_id} completed: deleted {items_deleted} items")
        return result
        
    except Exception as e:
        logger.error(f"Cleanup task {task_id} failed: {str(e)}", exc_info=True)
        raise
