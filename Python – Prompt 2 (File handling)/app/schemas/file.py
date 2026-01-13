"""File Pydantic schemas for request/response validation."""
from typing import Optional
from datetime import datetime
from pydantic import BaseModel, Field, ConfigDict


class FileUploadResponse(BaseModel):
    """Schema for file upload response."""
    id: int
    original_filename: str
    stored_filename: str
    mime_type: str
    file_size: int
    file_hash: Optional[str] = None
    uploader_id: Optional[int] = None
    created_at: datetime
    message: str = "File uploaded successfully"
    
    model_config = ConfigDict(from_attributes=True)


class FileMetadataResponse(BaseModel):
    """Schema for file metadata response."""
    id: int
    original_filename: str
    stored_filename: str
    mime_type: str
    file_size: int
    file_hash: Optional[str] = None
    uploader_id: Optional[int] = None
    created_at: datetime
    updated_at: Optional[datetime] = None
    
    model_config = ConfigDict(from_attributes=True)


class FileListResponse(BaseModel):
    """Schema for file list response."""
    files: list[FileMetadataResponse]
    total: int
    page: int = 1
    page_size: int = 100


class FileDeleteResponse(BaseModel):
    """Schema for file delete response."""
    message: str
    deleted_file_id: int
