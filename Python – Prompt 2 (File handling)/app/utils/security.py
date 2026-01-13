"""Security utilities for file operations."""
import hashlib
import secrets
from pathlib import Path
from typing import Optional
from app.utils.logger import logger


class FileSecurity:
    """Security utilities for file handling."""
    
    @staticmethod
    def generate_secure_filename(original_filename: str, user_id: Optional[int] = None) -> str:
        """Generate a secure, unique filename.
        
        Args:
            original_filename: Original filename
            user_id: Optional user ID to include in filename
            
        Returns:
            Secure filename with random component
        """
        # Get extension
        extension = Path(original_filename).suffix
        
        # Generate random component
        random_component = secrets.token_urlsafe(16)
        
        # Create secure filename
        if user_id:
            secure_name = f"{user_id}_{random_component}{extension}"
        else:
            secure_name = f"{random_component}{extension}"
        
        logger.debug(f"Generated secure filename: {secure_name} from {original_filename}")
        return secure_name
    
    @staticmethod
    def calculate_file_hash(file_path: Path) -> str:
        """Calculate SHA-256 hash of a file.
        
        Args:
            file_path: Path to the file
            
        Returns:
            SHA-256 hash as hex string
        """
        sha256_hash = hashlib.sha256()
        with open(file_path, "rb") as f:
            for byte_block in iter(lambda: f.read(4096), b""):
                sha256_hash.update(byte_block)
        
        file_hash = sha256_hash.hexdigest()
        logger.debug(f"Calculated hash for {file_path}: {file_hash}")
        return file_hash
    
    @staticmethod
    def is_safe_path(base_path: Path, file_path: Path) -> bool:
        """Check if file path is safe (prevents directory traversal).
        
        Args:
            base_path: Base directory path
            file_path: File path to check
            
        Returns:
            True if path is safe, False otherwise
        """
        try:
            # Resolve both paths to absolute
            base_resolved = base_path.resolve()
            file_resolved = file_path.resolve()
            
            # Check if file path is within base path
            is_safe = file_resolved.is_relative_to(base_resolved)
            
            if not is_safe:
                logger.warning(
                    f"Unsafe path detected: {file_path} is not within {base_path}"
                )
            
            return is_safe
        except Exception as e:
            logger.error(f"Error checking path safety: {str(e)}")
            return False
