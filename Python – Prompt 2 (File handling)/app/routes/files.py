"""File upload and download routes."""
from typing import List, Optional
from pathlib import Path
from fastapi import APIRouter, Depends, HTTPException, status, UploadFile, File, Query
from fastapi.responses import FileResponse, StreamingResponse
from sqlalchemy.orm import Session
from app.models.database import get_db
from app.schemas.file import (
    FileUploadResponse,
    FileMetadataResponse,
    FileListResponse,
    FileDeleteResponse
)
from app.services.file_service import FileService
from app.utils.logger import logger

router = APIRouter(prefix="/files", tags=["files"])


@router.post(
    "/upload",
    response_model=FileUploadResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Upload a file"
)
async def upload_file(
    file: UploadFile = File(...),
    uploader_id: Optional[int] = Query(None, description="Optional uploader user ID"),
    db: Session = Depends(get_db)
):
    """Upload a file with validation.
    
    The file will be validated for:
    - File size (must be within configured limits)
    - MIME type (must be in allowed list)
    - File extension (must be in allowed list)
    
    Args:
        file: File to upload
        uploader_id: Optional user ID of the uploader
        db: Database session
        
    Returns:
        File upload response with metadata
    """
    try:
        file_metadata = FileService.upload_file(db, file, uploader_id)
        
        return FileUploadResponse(
            id=file_metadata.id,
            original_filename=file_metadata.original_filename,
            stored_filename=file_metadata.stored_filename,
            mime_type=file_metadata.mime_type,
            file_size=file_metadata.file_size,
            file_hash=file_metadata.file_hash,
            uploader_id=file_metadata.uploader_id,
            created_at=file_metadata.created_at,
            message="File uploaded successfully"
        )
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Unexpected error during file upload: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error during file upload"
        )


@router.get(
    "/{file_id}",
    response_class=FileResponse,
    summary="Download a file"
)
async def download_file(
    file_id: int,
    db: Session = Depends(get_db)
):
    """Download a file by ID.
    
    Args:
        file_id: File ID
        db: Database session
        
    Returns:
        File response for download
        
    Raises:
        HTTPException: If file not found
    """
    try:
        file_metadata = FileService.get_file_metadata(db, file_id)
        file_path = FileService.get_file_path(db, file_id)
        
        logger.info(f"File download requested: ID {file_id} ({file_metadata.original_filename})")
        
        return FileResponse(
            path=file_path,
            filename=file_metadata.original_filename,
            media_type=file_metadata.mime_type,
            headers={
                "Content-Disposition": f'attachment; filename="{file_metadata.original_filename}"'
            }
        )
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Unexpected error during file download: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error during file download"
        )


@router.get(
    "/{file_id}/metadata",
    response_model=FileMetadataResponse,
    summary="Get file metadata"
)
async def get_file_metadata(
    file_id: int,
    db: Session = Depends(get_db)
):
    """Get file metadata by ID.
    
    Args:
        file_id: File ID
        db: Database session
        
    Returns:
        File metadata
        
    Raises:
        HTTPException: If file not found
    """
    try:
        file_metadata = FileService.get_file_metadata(db, file_id)
        return file_metadata
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Unexpected error retrieving file metadata: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.get(
    "",
    response_model=FileListResponse,
    summary="List files"
)
async def list_files(
    skip: int = Query(0, ge=0, description="Number of files to skip"),
    limit: int = Query(100, ge=1, le=1000, description="Maximum number of files to return"),
    uploader_id: Optional[int] = Query(None, description="Filter by uploader ID"),
    db: Session = Depends(get_db)
):
    """List all files with pagination.
    
    Args:
        skip: Number of files to skip
        limit: Maximum number of files to return
        uploader_id: Optional filter by uploader ID
        db: Database session
        
    Returns:
        List of files with pagination info
    """
    try:
        files, total = FileService.list_files(db, skip=skip, limit=limit, uploader_id=uploader_id)
        
        return FileListResponse(
            files=[FileMetadataResponse.model_validate(f) for f in files],
            total=total,
            page=(skip // limit) + 1 if limit > 0 else 1,
            page_size=limit
        )
    except Exception as e:
        logger.error(f"Unexpected error listing files: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.delete(
    "/{file_id}",
    response_model=FileDeleteResponse,
    summary="Delete a file"
)
async def delete_file(
    file_id: int,
    db: Session = Depends(get_db)
):
    """Delete a file and its metadata.
    
    Args:
        file_id: File ID
        db: Database session
        
    Returns:
        Delete confirmation
        
    Raises:
        HTTPException: If file not found
    """
    try:
        deleted_file = FileService.delete_file(db, file_id)
        
        logger.info(f"File deleted: ID {file_id} ({deleted_file.original_filename})")
        
        return FileDeleteResponse(
            message="File deleted successfully",
            deleted_file_id=file_id
        )
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Unexpected error deleting file: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error during file deletion"
        )
