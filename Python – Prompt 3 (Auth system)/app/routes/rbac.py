"""Role-Based Access Control routes."""
from typing import List
from fastapi import APIRouter, Depends, HTTPException, status
from sqlalchemy.orm import Session
from app.models.database import get_db
from app.models.user import User
from app.schemas.role import (
    RoleCreate,
    RoleUpdate,
    RoleResponse,
    PermissionCreate,
    PermissionResponse,
    UserRoleAssign
)
from app.services.auth_service import AuthService
from app.services.rbac_service import RBACService
from app.middleware.rbac_middleware import require_role, require_permission
from app.utils.logger import logger

router = APIRouter(prefix="/rbac", tags=["rbac"])


@router.post("/roles", response_model=RoleResponse, status_code=status.HTTP_201_CREATED)
async def create_role(
    role_data: RoleCreate,
    current_user: User = Depends(require_permission("roles", "create")),
    db: Session = Depends(get_db)
):
    """Create a new role (requires roles:create permission).
    
    Args:
        role_data: Role creation data
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        Created role
    """
    try:
        role = RBACService.create_role(
            db,
            role_data.name,
            role_data.description,
            role_data.permission_ids
        )
        return role
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error creating role: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.get("/roles", response_model=List[RoleResponse])
async def list_roles(
    current_user: User = Depends(require_permission("roles", "read")),
    db: Session = Depends(get_db)
):
    """List all active roles (requires roles:read permission).
    
    Args:
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        List of roles
    """
    try:
        roles = RBACService.get_all_roles(db)
        return roles
    except Exception as e:
        logger.error(f"Error listing roles: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.post("/permissions", response_model=PermissionResponse, status_code=status.HTTP_201_CREATED)
async def create_permission(
    permission_data: PermissionCreate,
    current_user: User = Depends(require_permission("permissions", "create")),
    db: Session = Depends(get_db)
):
    """Create a new permission (requires permissions:create permission).
    
    Args:
        permission_data: Permission creation data
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        Created permission
    """
    try:
        permission = RBACService.create_permission(
            db,
            permission_data.name,
            permission_data.resource,
            permission_data.action,
            permission_data.description
        )
        return permission
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error creating permission: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.get("/permissions", response_model=List[PermissionResponse])
async def list_permissions(
    current_user: User = Depends(require_permission("permissions", "read")),
    db: Session = Depends(get_db)
):
    """List all permissions (requires permissions:read permission).
    
    Args:
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        List of permissions
    """
    try:
        permissions = RBACService.get_all_permissions(db)
        return permissions
    except Exception as e:
        logger.error(f"Error listing permissions: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.post("/users/{user_id}/roles", response_model=UserResponse)
async def assign_roles_to_user(
    user_id: int,
    role_data: UserRoleAssign,
    current_user: User = Depends(require_permission("users", "update")),
    db: Session = Depends(get_db)
):
    """Assign roles to a user (requires users:update permission).
    
    Args:
        user_id: User ID
        role_data: Role assignment data
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        Updated user
    """
    try:
        from app.models.user import User as UserModel
        user = db.query(UserModel).filter(UserModel.id == user_id).first()
        if not user:
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail="User not found"
            )
        
        user = RBACService.assign_roles_to_user(db, user, role_data.role_ids)
        return UserResponse(
            id=user.id,
            username=user.username,
            email=user.email,
            full_name=user.full_name,
            is_active=user.is_active,
            is_verified=user.is_verified,
            created_at=user.created_at,
            updated_at=user.updated_at,
            last_login=user.last_login,
            roles=[role.name for role in user.roles]
        )
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error assigning roles: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.get("/users/{user_id}/permissions", response_model=List[PermissionResponse])
async def get_user_permissions(
    user_id: int,
    current_user: User = Depends(require_permission("users", "read")),
    db: Session = Depends(get_db)
):
    """Get all permissions for a user (requires users:read permission).
    
    Args:
        user_id: User ID
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        List of user permissions
    """
    try:
        from app.models.user import User as UserModel
        user = db.query(UserModel).filter(UserModel.id == user_id).first()
        if not user:
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail="User not found"
            )
        
        permissions = RBACService.get_user_permissions(db, user)
        return permissions
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error getting user permissions: {str(e)}", exc_info=True)
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )
