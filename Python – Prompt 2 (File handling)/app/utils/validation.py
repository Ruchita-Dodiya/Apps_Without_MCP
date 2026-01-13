"""File validation utilities."""
import magic
import mimetypes
from pathlib import Path
from typing import Optional, Tuple
from fastapi import UploadFile, HTTPException, status
from app.config import settings
from app.utils.logger import logger


class FileValidator:
    """Validator for file uploads."""
    
    @staticmethod
    def validate_file_size(file: UploadFile) -> None:
        """Validate file size against configured limits.
        
        Args:
            file: UploadFile object
            
        Raises:
            HTTPException: If file size exceeds limit
        """
        # Get file size by reading the file
        file.file.seek(0, 2)  # Seek to end
        file_size = file.file.tell()
        file.file.seek(0)  # Reset to beginning
        
        if file_size > settings.MAX_FILE_SIZE:
            logger.warning(
                f"File size validation failed: {file.filename} "
                f"({file_size} bytes) exceeds limit ({settings.MAX_FILE_SIZE} bytes)"
            )
            raise HTTPException(
                status_code=status.HTTP_413_REQUEST_ENTITY_TOO_LARGE,
                detail=f"File size exceeds maximum allowed size of {settings.MAX_FILE_SIZE / (1024*1024):.1f}MB"
            )
        
        logger.debug(f"File size validation passed: {file.filename} ({file_size} bytes)")
    
    @staticmethod
    def validate_mime_type(file: UploadFile) -> Tuple[str, str]:
        """Validate MIME type and extension.
        
        Args:
            file: UploadFile object
            
        Returns:
            Tuple of (detected_mime_type, file_extension)
            
        Raises:
            HTTPException: If MIME type or extension is not allowed
        """
        filename = file.filename or "unknown"
        file_extension = Path(filename).suffix.lower()
        
        # Check extension first
        if file_extension not in settings.ALLOWED_EXTENSIONS:
            logger.warning(
                f"File extension validation failed: {filename} "
                f"(extension: {file_extension})"
            )
            raise HTTPException(
                status_code=status.HTTP_415_UNSUPPORTED_MEDIA_TYPE,
                detail=f"File extension '{file_extension}' is not allowed. "
                       f"Allowed extensions: {', '.join(settings.ALLOWED_EXTENSIONS)}"
            )
        
        # Detect MIME type from content
        try:
            file_content = file.file.read(1024)  # Read first 1KB for MIME detection
            file.file.seek(0)  # Reset to beginning
            
            # Use python-magic to detect MIME type
            detected_mime = magic.Magic(mime=True)
            mime_type = detected_mime.from_buffer(file_content)
            
            # Fallback to mimetypes if magic fails
            if not mime_type or mime_type == "application/octet-stream":
                mime_type, _ = mimetypes.guess_type(filename)
                if not mime_type:
                    mime_type = file.content_type or "application/octet-stream"
        except Exception as e:
            logger.warning(f"MIME type detection failed for {filename}: {str(e)}")
            # Fallback to content-type header or mimetypes
            mime_type = file.content_type or mimetypes.guess_type(filename)[0] or "application/octet-stream"
        
        # Validate MIME type
        if mime_type not in settings.ALLOWED_MIME_TYPES:
            logger.warning(
                f"MIME type validation failed: {filename} "
                f"(detected: {mime_type})"
            )
            raise HTTPException(
                status_code=status.HTTP_415_UNSUPPORTED_MEDIA_TYPE,
                detail=f"MIME type '{mime_type}' is not allowed. "
                       f"Allowed types: {', '.join(settings.ALLOWED_MIME_TYPES)}"
            )
        
        logger.debug(
            f"MIME type validation passed: {filename} "
            f"(type: {mime_type}, extension: {file_extension})"
        )
        return mime_type, file_extension
    
    @staticmethod
    def validate_filename(filename: str) -> str:
        """Validate and sanitize filename.
        
        Args:
            filename: Original filename
            
        Returns:
            Sanitized filename
            
        Raises:
            HTTPException: If filename is invalid
        """
        if not filename or len(filename) == 0:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Filename cannot be empty"
            )
        
        # Remove path components and dangerous characters
        sanitized = Path(filename).name
        sanitized = "".join(c for c in sanitized if c.isalnum() or c in "._- ")
        sanitized = sanitized.strip()
        
        if not sanitized:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Invalid filename"
            )
        
        # Limit filename length
        if len(sanitized) > 255:
            sanitized = sanitized[:255]
        
        return sanitized
    
    @staticmethod
    def validate_file(file: UploadFile) -> Tuple[str, str]:
        """Perform all file validations.
        
        Args:
            file: UploadFile object
            
        Returns:
            Tuple of (mime_type, file_extension)
            
        Raises:
            HTTPException: If validation fails
        """
        # Validate filename
        if file.filename:
            file.filename = FileValidator.validate_filename(file.filename)
        
        # Validate file size
        FileValidator.validate_file_size(file)
        
        # Validate MIME type and extension
        mime_type, extension = FileValidator.validate_mime_type(file)
        
        logger.info(
            f"File validation passed: {file.filename} "
            f"(type: {mime_type}, extension: {extension})"
        )
        
        return mime_type, extension
