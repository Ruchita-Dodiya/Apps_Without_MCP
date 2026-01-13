"""File metadata model."""
from sqlalchemy import Column, Integer, String, DateTime, BigInteger
from sqlalchemy.sql import func
from app.models.database import Base


class FileMetadata(Base):
    """File metadata model for tracking uploaded files."""
    
    __tablename__ = "file_metadata"
    
    id = Column(Integer, primary_key=True, index=True)
    original_filename = Column(String, nullable=False)
    stored_filename = Column(String, unique=True, nullable=False, index=True)
    file_path = Column(String, nullable=False)
    mime_type = Column(String, nullable=False)
    file_size = Column(BigInteger, nullable=False)
    file_hash = Column(String, nullable=True)  # SHA-256 hash
    uploader_id = Column(Integer, nullable=True)  # Optional user ID
    created_at = Column(DateTime(timezone=True), server_default=func.now())
    updated_at = Column(DateTime(timezone=True), onupdate=func.now())
