"""Main FastAPI application for file upload/download service."""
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
from app.routes import files

# Create database tables
Base.metadata.create_all(bind=engine)

# Create FastAPI app
app = FastAPI(
    title=settings.APP_NAME,
    version=settings.APP_VERSION,
    debug=settings.DEBUG,
    description="Secure file upload and download service with validation and logging"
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
app.include_router(files.router)


@app.on_event("startup")
async def startup_event():
    """Log application startup and configuration."""
    logger.info(f"Starting {settings.APP_NAME} v{settings.APP_VERSION}")
    logger.info(f"Upload directory: {settings.UPLOAD_DIR}")
    logger.info(f"Max file size: {settings.MAX_FILE_SIZE / (1024*1024):.1f}MB")
    logger.info(f"Allowed MIME types: {', '.join(settings.ALLOWED_MIME_TYPES)}")
    logger.info(f"Allowed extensions: {', '.join(settings.ALLOWED_EXTENSIONS)}")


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
            "upload": "POST /files/upload",
            "download": "GET /files/{file_id}",
            "list": "GET /files",
            "metadata": "GET /files/{file_id}/metadata",
            "delete": "DELETE /files/{file_id}"
        }
    }


@app.get("/health", tags=["health"])
async def health_check():
    """Health check endpoint."""
    from pathlib import Path
    upload_dir = Path(settings.UPLOAD_DIR)
    return {
        "status": "healthy",
        "upload_directory_exists": upload_dir.exists(),
        "upload_directory_writable": upload_dir.is_dir() and (upload_dir / ".test").touch() or False
    }
