"""Role-Based Access Control middleware."""
from typing import Callable, List, Optional
from fastapi import Request, HTTPException, status, Depends
from sqlalchemy.orm import Session
from app.models.database import get_db
from app.models.user import User
from app.services.rbac_service import RBACService
from app.services.auth_service import AuthService
from app.utils.logger import logger


def require_role(role_name: str):
    """Dependency to require a specific role.
    
    Args:
        role_name: Name of the required role
        
    Returns:
        Dependency function
    """
    def role_checker(
        current_user: User = Depends(AuthService.get_current_user),
        db: Session = Depends(get_db)
    ) -> User:
        """Check if user has the required role."""
        if not RBACService.user_has_role(db, current_user, role_name):
            logger.warning(
                f"Access denied: user '{current_user.username}' does not have role '{role_name}'"
            )
            raise HTTPException(
                status_code=status.HTTP_403_FORBIDDEN,
                detail=f"Requires role: {role_name}"
            )
        return current_user
    
    return role_checker


def require_permission(resource: str, action: str):
    """Dependency to require a specific permission.
    
    Args:
        resource: Resource name (e.g., "users", "posts")
        action: Action name (e.g., "create", "read", "update", "delete")
        
    Returns:
        Dependency function
    """
    def permission_checker(
        current_user: User = Depends(AuthService.get_current_user),
        db: Session = Depends(get_db)
    ) -> User:
        """Check if user has the required permission."""
        if not RBACService.user_has_permission(db, current_user, resource, action):
            logger.warning(
                f"Access denied: user '{current_user.username}' does not have "
                f"permission '{resource}:{action}'"
            )
            raise HTTPException(
                status_code=status.HTTP_403_FORBIDDEN,
                detail=f"Requires permission: {resource}:{action}"
            )
        return current_user
    
    return permission_checker


def require_any_role(role_names: List[str]):
    """Dependency to require any one of the specified roles.
    
    Args:
        role_names: List of role names (user must have at least one)
        
    Returns:
        Dependency function
    """
    def role_checker(
        current_user: User = Depends(AuthService.get_current_user),
        db: Session = Depends(get_db)
    ) -> User:
        """Check if user has at least one of the required roles."""
        user_roles = {role.name for role in current_user.roles if role.is_active}
        if not any(role_name in user_roles for role_name in role_names):
            logger.warning(
                f"Access denied: user '{current_user.username}' does not have any of "
                f"the required roles: {role_names}"
            )
            raise HTTPException(
                status_code=status.HTTP_403_FORBIDDEN,
                detail=f"Requires one of the following roles: {', '.join(role_names)}"
            )
        return current_user
    
    return role_checker


def require_all_roles(role_names: List[str]):
    """Dependency to require all of the specified roles.
    
    Args:
        role_names: List of role names (user must have all)
        
    Returns:
        Dependency function
    """
    def role_checker(
        current_user: User = Depends(AuthService.get_current_user),
        db: Session = Depends(get_db)
    ) -> User:
        """Check if user has all of the required roles."""
        user_roles = {role.name for role in current_user.roles if role.is_active}
        missing_roles = set(role_names) - user_roles
        if missing_roles:
            logger.warning(
                f"Access denied: user '{current_user.username}' is missing roles: {missing_roles}"
            )
            raise HTTPException(
                status_code=status.HTTP_403_FORBIDDEN,
                detail=f"Requires all of the following roles: {', '.join(role_names)}"
            )
        return current_user
    
    return role_checker
