"""File service for secure upload and download operations."""
import shutil
from pathlib import Path
from typing import List, Optional
from sqlalchemy.orm import Session
from fastapi import HTTPException, status, UploadFile
from app.config import settings
from app.models.file import FileMetadata
from app.models.database import get_db
from app.utils.validation import FileValidator
from app.utils.security import FileSecurity
from app.utils.logger import logger


class FileService:
    """Service for file upload and download operations."""
    
    @staticmethod
    def upload_file(
        db: Session,
        file: UploadFile,
        uploader_id: Optional[int] = None
    ) -> FileMetadata:
        """Upload and store a file securely.
        
        Args:
            db: Database session
            file: UploadFile object
            uploader_id: Optional user ID of the uploader
            
        Returns:
            FileMetadata object
            
        Raises:
            HTTPException: If upload fails
        """
        try:
            # Validate file
            mime_type, extension = FileValidator.validate_file(file)
            
            # Generate secure filename
            secure_filename = FileSecurity.generate_secure_filename(
                file.filename or "unknown",
                uploader_id
            )
            
            # Create file path
            upload_dir = Path(settings.UPLOAD_DIR)
            file_path = upload_dir / secure_filename
            
            # Ensure path is safe
            if not FileSecurity.is_safe_path(upload_dir, file_path):
                raise HTTPException(
                    status_code=status.HTTP_400_BAD_REQUEST,
                    detail="Invalid file path"
                )
            
            # Save file to disk
            with open(file_path, "wb") as buffer:
                shutil.copyfileobj(file.file, buffer)
            
            # Calculate file hash
            file_hash = FileSecurity.calculate_file_hash(file_path)
            
            # Get file size
            file_size = file_path.stat().st_size
            
            # Store metadata in database
            db_file = FileMetadata(
                original_filename=file.filename or "unknown",
                stored_filename=secure_filename,
                file_path=str(file_path),
                mime_type=mime_type,
                file_size=file_size,
                file_hash=file_hash,
                uploader_id=uploader_id
            )
            db.add(db_file)
            db.commit()
            db.refresh(db_file)
            
            logger.info(
                f"File uploaded successfully: {file.filename} -> {secure_filename} "
                f"(ID: {db_file.id}, Size: {file_size} bytes)"
            )
            
            return db_file
            
        except HTTPException:
            raise
        except Exception as e:
            logger.error(f"Error uploading file {file.filename}: {str(e)}", exc_info=True)
            # Clean up file if it was created
            if 'file_path' in locals() and file_path.exists():
                try:
                    file_path.unlink()
                except Exception:
                    pass
            raise HTTPException(
                status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
                detail=f"Failed to upload file: {str(e)}"
            )
    
    @staticmethod
    def get_file_metadata(db: Session, file_id: int) -> FileMetadata:
        """Get file metadata by ID.
        
        Args:
            db: Database session
            file_id: File ID
            
        Returns:
            FileMetadata object
            
        Raises:
            HTTPException: If file not found
        """
        file_metadata = db.query(FileMetadata).filter(FileMetadata.id == file_id).first()
        if not file_metadata:
            logger.warning(f"File metadata not found: ID {file_id}")
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail="File not found"
            )
        return file_metadata
    
    @staticmethod
    def get_file_path(db: Session, file_id: int) -> Path:
        """Get file path for download.
        
        Args:
            db: Database session
            file_id: File ID
            
        Returns:
            Path to the file
            
        Raises:
            HTTPException: If file not found or file doesn't exist on disk
        """
        file_metadata = FileService.get_file_metadata(db, file_id)
        file_path = Path(file_metadata.file_path)
        
        if not file_path.exists():
            logger.error(f"File not found on disk: {file_path} (ID: {file_id})")
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail="File not found on storage"
            )
        
        # Verify path safety
        upload_dir = Path(settings.UPLOAD_DIR)
        if not FileSecurity.is_safe_path(upload_dir, file_path):
            logger.error(f"Unsafe file path detected: {file_path}")
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Invalid file path"
            )
        
        return file_path
    
    @staticmethod
    def list_files(
        db: Session,
        skip: int = 0,
        limit: int = 100,
        uploader_id: Optional[int] = None
    ) -> tuple[List[FileMetadata], int]:
        """List files with optional filtering.
        
        Args:
            db: Database session
            skip: Number of files to skip
            limit: Maximum number of files to return
            uploader_id: Optional filter by uploader ID
            
        Returns:
            Tuple of (list of files, total count)
        """
        query = db.query(FileMetadata)
        
        if uploader_id is not None:
            query = query.filter(FileMetadata.uploader_id == uploader_id)
        
        total = query.count()
        files = query.order_by(FileMetadata.created_at.desc()).offset(skip).limit(limit).all()
        
        logger.debug(f"Retrieved {len(files)} files (total: {total})")
        return files, total
    
    @staticmethod
    def delete_file(db: Session, file_id: int) -> FileMetadata:
        """Delete a file and its metadata.
        
        Args:
            db: Database session
            file_id: File ID
            
        Returns:
            Deleted FileMetadata object
            
        Raises:
            HTTPException: If file not found
        """
        file_metadata = FileService.get_file_metadata(db, file_id)
        file_path = Path(file_metadata.file_path)
        
        # Delete file from disk
        if file_path.exists():
            try:
                file_path.unlink()
                logger.info(f"File deleted from disk: {file_path}")
            except Exception as e:
                logger.error(f"Error deleting file from disk {file_path}: {str(e)}")
                # Continue with metadata deletion even if file deletion fails
        
        # Delete metadata from database
        db.delete(file_metadata)
        db.commit()
        
        logger.info(f"File metadata deleted: ID {file_id}")
        return file_metadata
    
    @staticmethod
    def get_file_by_hash(db: Session, file_hash: str) -> Optional[FileMetadata]:
        """Get file metadata by hash (for duplicate detection).
        
        Args:
            db: Database session
            file_hash: SHA-256 hash of the file
            
        Returns:
            FileMetadata object or None if not found
        """
        return db.query(FileMetadata).filter(FileMetadata.file_hash == file_hash).first()
