"""Authentication service."""
from datetime import timedelta
from typing import Optional
from sqlalchemy.orm import Session
from fastapi import Depends, HTTPException, status
from fastapi.security import OAuth2PasswordBearer
from app.models.database import get_db
from app.models.user import User
from app.schemas.user import UserCreate, TokenData
from app.utils.security import verify_password, get_password_hash, create_access_token, decode_access_token
from app.config import settings
from app.utils.logger import logger

oauth2_scheme = OAuth2PasswordBearer(tokenUrl="auth/login")


class AuthService:
    """Service for authentication operations."""
    
    @staticmethod
    def authenticate_user(db: Session, username: str, password: str) -> Optional[User]:
        """Authenticate a user by username and password.
        
        Args:
            db: Database session
            username: Username
            password: Plain text password
            
        Returns:
            User if authenticated, None otherwise
        """
        user = db.query(User).filter(User.username == username).first()
        if not user:
            logger.warning(f"Authentication failed: user '{username}' not found")
            return None
        
        if not verify_password(password, user.hashed_password):
            logger.warning(f"Authentication failed: invalid password for user '{username}'")
            return None
        
        if not user.is_active:
            logger.warning(f"Authentication failed: user '{username}' is inactive")
            return None
        
        logger.info(f"User '{username}' authenticated successfully")
        return user
    
    @staticmethod
    def create_user(db: Session, user_data: UserCreate) -> User:
        """Create a new user.
        
        Args:
            db: Database session
            user_data: User creation data
            
        Returns:
            Created user
            
        Raises:
            HTTPException: If username or email already exists
        """
        # Check if username exists
        existing_user = db.query(User).filter(User.username == user_data.username).first()
        if existing_user:
            logger.warning(f"User creation failed: username '{user_data.username}' already exists")
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Username already registered"
            )
        
        # Check if email exists
        existing_email = db.query(User).filter(User.email == user_data.email).first()
        if existing_email:
            logger.warning(f"User creation failed: email '{user_data.email}' already exists")
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Email already registered"
            )
        
        # Create user
        hashed_password = get_password_hash(user_data.password)
        db_user = User(
            username=user_data.username,
            email=user_data.email,
            hashed_password=hashed_password
        )
        db.add(db_user)
        db.commit()
        db.refresh(db_user)
        
        logger.info(f"User '{user_data.username}' created successfully")
        return db_user
    
    @staticmethod
    def get_current_user(
        db: Session = Depends(get_db),
        token: str = Depends(oauth2_scheme)
    ) -> User:
        """Get the current authenticated user from token.
        
        Args:
            db: Database session
            token: JWT token
            
        Returns:
            Current user
            
        Raises:
            HTTPException: If token is invalid or user not found
        """
        credentials_exception = HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Could not validate credentials",
            headers={"WWW-Authenticate": "Bearer"},
        )
        
        token_data = decode_access_token(token)
        if token_data is None:
            logger.warning("Token validation failed: invalid token")
            raise credentials_exception
        
        username: str = token_data.get("sub")
        if username is None:
            logger.warning("Token validation failed: missing username in token")
            raise credentials_exception
        
        user = db.query(User).filter(User.username == username).first()
        if user is None:
            logger.warning(f"Token validation failed: user '{username}' not found")
            raise credentials_exception
        
        if not user.is_active:
            logger.warning(f"Token validation failed: user '{username}' is inactive")
            raise HTTPException(
                status_code=status.HTTP_403_FORBIDDEN,
                detail="User is inactive"
            )
        
        return user
    
    @staticmethod
    def create_access_token_for_user(user: User) -> str:
        """Create an access token for a user.
        
        Args:
            user: User object
            
        Returns:
            JWT access token
        """
        access_token_expires = timedelta(minutes=settings.ACCESS_TOKEN_EXPIRE_MINUTES)
        access_token = create_access_token(
            data={"sub": user.username},
            expires_delta=access_token_expires
        )
        return access_token
