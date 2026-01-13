"""Task routes for triggering and managing background tasks."""
from typing import List, Optional
from fastapi import APIRouter, Depends, HTTPException, status, Query
from sqlalchemy.orm import Session
from app.models.database import get_db
from app.models.task import TaskStatus
from app.schemas.task import (
    ProcessDataRequest,
    SendEmailRequest,
    GenerateReportRequest,
    CleanupRequest,
    TaskResponse,
    TaskStatusResponse,
    TaskListResponse,
    TaskCancelResponse,
    TaskRetryResponse
)
from app.services.task_service import TaskService
from app.tasks.background_tasks import (
    process_data_task,
    send_email_task,
    generate_report_task,
    cleanup_old_data_task
)
from app.utils.logger import logger

router = APIRouter(prefix="/tasks", tags=["tasks"])


@router.post("/process-data", response_model=TaskResponse, status_code=status.HTTP_202_ACCEPTED)
async def trigger_process_data(
    request: ProcessDataRequest,
    db: Session = Depends(get_db)
):
    """Trigger a process_data background task.
    
    Args:
        request: Process data request
        db: Database session
        
    Returns:
        Task creation response
    """
    try:
        # Trigger the task
        result = process_data_task.delay(request.data, request.delay)
        
        # Create task record
        task = TaskService.create_task_record(
            db,
            result.id,
            "process_data",
            {"data": request.data, "delay": request.delay}
        )
        
        logger.info(f"Process data task triggered: {result.id}")
        
        return TaskResponse(
            task_id=result.id,
            task_name="process_data",
            status=TaskStatus.PENDING.value,
            message="Task created successfully"
        )
    except Exception as e:
        logger.error(f"Error triggering process_data task: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail=f"Failed to trigger task: {str(e)}"
        )


@router.post("/send-email", response_model=TaskResponse, status_code=status.HTTP_202_ACCEPTED)
async def trigger_send_email(
    request: SendEmailRequest,
    db: Session = Depends(get_db)
):
    """Trigger a send_email background task.
    
    Args:
        request: Send email request
        db: Database session
        
    Returns:
        Task creation response
    """
    try:
        # Trigger the task
        result = send_email_task.delay(request.to, request.subject, request.body)
        
        # Create task record
        task = TaskService.create_task_record(
            db,
            result.id,
            "send_email",
            {"to": request.to, "subject": request.subject}
        )
        
        logger.info(f"Send email task triggered: {result.id}")
        
        return TaskResponse(
            task_id=result.id,
            task_name="send_email",
            status=TaskStatus.PENDING.value,
            message="Task created successfully"
        )
    except Exception as e:
        logger.error(f"Error triggering send_email task: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail=f"Failed to trigger task: {str(e)}"
        )


@router.post("/generate-report", response_model=TaskResponse, status_code=status.HTTP_202_ACCEPTED)
async def trigger_generate_report(
    request: GenerateReportRequest,
    db: Session = Depends(get_db)
):
    """Trigger a generate_report background task.
    
    Args:
        request: Generate report request
        db: Database session
        
    Returns:
        Task creation response
    """
    try:
        # Trigger the task
        result = generate_report_task.delay(request.report_type, request.filters)
        
        # Create task record
        task = TaskService.create_task_record(
            db,
            result.id,
            "generate_report",
            {"report_type": request.report_type, "filters": request.filters}
        )
        
        logger.info(f"Generate report task triggered: {result.id}")
        
        return TaskResponse(
            task_id=result.id,
            task_name="generate_report",
            status=TaskStatus.PENDING.value,
            message="Task created successfully"
        )
    except Exception as e:
        logger.error(f"Error triggering generate_report task: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail=f"Failed to trigger task: {str(e)}"
        )


@router.post("/cleanup", response_model=TaskResponse, status_code=status.HTTP_202_ACCEPTED)
async def trigger_cleanup(
    request: CleanupRequest,
    db: Session = Depends(get_db)
):
    """Trigger a cleanup_old_data background task.
    
    Args:
        request: Cleanup request
        db: Database session
        
    Returns:
        Task creation response
    """
    try:
        # Trigger the task
        result = cleanup_old_data_task.delay(request.days)
        
        # Create task record
        task = TaskService.create_task_record(
            db,
            result.id,
            "cleanup_old_data",
            {"days": request.days}
        )
        
        logger.info(f"Cleanup task triggered: {result.id}")
        
        return TaskResponse(
            task_id=result.id,
            task_name="cleanup_old_data",
            status=TaskStatus.PENDING.value,
            message="Task created successfully"
        )
    except Exception as e:
        logger.error(f"Error triggering cleanup task: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail=f"Failed to trigger task: {str(e)}"
        )


@router.get("/{task_id}", response_model=TaskStatusResponse)
async def get_task_status(
    task_id: str,
    db: Session = Depends(get_db)
):
    """Get task status by ID.
    
    Args:
        task_id: Task ID
        db: Database session
        
    Returns:
        Task status information
    """
    try:
        status_info = TaskService.get_task_status(db, task_id)
        return TaskStatusResponse(**status_info)
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error getting task status: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.get("", response_model=TaskListResponse)
async def list_tasks(
    skip: int = Query(0, ge=0, description="Number of tasks to skip"),
    limit: int = Query(100, ge=1, le=1000, description="Maximum number of tasks to return"),
    status_filter: Optional[str] = Query(None, description="Filter by status"),
    task_name: Optional[str] = Query(None, description="Filter by task name"),
    db: Session = Depends(get_db)
):
    """List all tasks with optional filtering.
    
    Args:
        skip: Number of tasks to skip
        limit: Maximum number of tasks to return
        status_filter: Optional status filter
        task_name: Optional task name filter
        db: Database session
        
    Returns:
        List of tasks
    """
    try:
        # Parse status filter
        status_enum = None
        if status_filter:
            try:
                status_enum = TaskStatus(status_filter.upper())
            except ValueError:
                raise HTTPException(
                    status_code=status.HTTP_400_BAD_REQUEST,
                    detail=f"Invalid status filter: {status_filter}"
                )
        
        tasks, total = TaskService.list_tasks(
            db,
            skip=skip,
            limit=limit,
            status_filter=status_enum,
            task_name=task_name
        )
        
        # Convert to response format
        task_list = []
        for task in tasks:
            status_info = TaskService.get_task_status(db, task.task_id)
            task_list.append(TaskStatusResponse(**status_info))
        
        return TaskListResponse(
            tasks=task_list,
            total=total,
            page=(skip // limit) + 1 if limit > 0 else 1,
            page_size=limit
        )
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error listing tasks: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.delete("/{task_id}", response_model=TaskCancelResponse)
async def cancel_task(
    task_id: str,
    db: Session = Depends(get_db)
):
    """Cancel a task.
    
    Args:
        task_id: Task ID
        db: Database session
        
    Returns:
        Cancellation result
    """
    try:
        result = TaskService.cancel_task(db, task_id)
        return TaskCancelResponse(**result)
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error cancelling task: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.post("/{task_id}/retry", response_model=TaskRetryResponse)
async def retry_task(
    task_id: str,
    db: Session = Depends(get_db)
):
    """Retry a failed task.
    
    Args:
        task_id: Task ID
        db: Database session
        
    Returns:
        Retry result
    """
    try:
        result = TaskService.retry_task(db, task_id)
        return TaskRetryResponse(**result)
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error retrying task: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )
