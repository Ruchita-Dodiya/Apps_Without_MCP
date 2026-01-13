"""Main FastAPI application for background task service."""
from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
from fastapi.exceptions import RequestValidationError
from starlette.exceptions import HTTPException as StarletteHTTPException
from app.config import settings
from app.utils.logger import logger
from app.models.database import Base, engine
from app.exceptions import (
    validation_exception_handler,
    http_exception_handler,
    general_exception_handler
)
from app.routes import tasks

# Create database tables
Base.metadata.create_all(bind=engine)

# Create FastAPI app
app = FastAPI(
    title=settings.APP_NAME,
    version=settings.APP_VERSION,
    debug=settings.DEBUG,
    description="Background task processing service with Celery"
)

# Add CORS middleware
app.add_middleware(
    CORSMiddleware,
    allow_origins=settings.CORS_ORIGINS,
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# Add exception handlers
app.add_exception_handler(RequestValidationError, validation_exception_handler)
app.add_exception_handler(StarletteHTTPException, http_exception_handler)
app.add_exception_handler(Exception, general_exception_handler)

# Include routers
app.include_router(tasks.router)


@app.on_event("startup")
async def startup_event():
    """Log application startup."""
    logger.info(f"Starting {settings.APP_NAME} v{settings.APP_VERSION}")
    logger.info(f"Celery Broker: {settings.CELERY_BROKER_URL}")
    logger.info(f"Celery Backend: {settings.CELERY_RESULT_BACKEND}")
    logger.info(f"Task Time Limit: {settings.CELERY_TASK_TIME_LIMIT}s")


@app.on_event("shutdown")
async def shutdown_event():
    """Log application shutdown."""
    logger.info(f"Shutting down {settings.APP_NAME}")


@app.get("/", tags=["root"])
async def root():
    """Root endpoint."""
    return {
        "message": f"Welcome to {settings.APP_NAME}",
        "version": settings.APP_VERSION,
        "docs": "/docs",
        "endpoints": {
            "trigger_tasks": {
                "process_data": "POST /tasks/process-data",
                "send_email": "POST /tasks/send-email",
                "generate_report": "POST /tasks/generate-report",
                "cleanup": "POST /tasks/cleanup"
            },
            "manage_tasks": {
                "get_task": "GET /tasks/{task_id}",
                "list_tasks": "GET /tasks",
                "cancel_task": "DELETE /tasks/{task_id}",
                "retry_task": "POST /tasks/{task_id}/retry"
            }
        }
    }


@app.get("/health", tags=["health"])
async def health_check():
    """Health check endpoint."""
    from app.celery_app import celery_app
    
    # Check Celery connection
    try:
        inspect = celery_app.control.inspect()
        active_workers = inspect.active()
        if active_workers is None:
            celery_status = "no_workers"
        else:
            celery_status = "connected"
    except Exception as e:
        logger.warning(f"Celery health check failed: {str(e)}")
        celery_status = "error"
    
    return {
        "status": "healthy",
        "celery": celery_status
    }
