"""Role-Based Access Control (RBAC) service."""
from typing import List, Optional
from sqlalchemy.orm import Session
from fastapi import HTTPException, status
from app.models.user import User
from app.models.role import Role, Permission
from app.utils.logger import logger


class RBACService:
    """Service for RBAC operations."""
    
    @staticmethod
    def get_user_roles(db: Session, user: User) -> List[Role]:
        """Get all roles for a user.
        
        Args:
            db: Database session
            user: User object
            
        Returns:
            List of Role objects
        """
        return user.roles
    
    @staticmethod
    def get_user_permissions(db: Session, user: User) -> List[Permission]:
        """Get all permissions for a user (from all their roles).
        
        Args:
            db: Database session
            user: User object
            
        Returns:
            List of unique Permission objects
        """
        permissions = set()
        for role in user.roles:
            if role.is_active:
                permissions.update(role.permissions)
        return list(permissions)
    
    @staticmethod
    def user_has_role(db: Session, user: User, role_name: str) -> bool:
        """Check if user has a specific role.
        
        Args:
            db: Database session
            user: User object
            role_name: Name of the role to check
            
        Returns:
            True if user has the role, False otherwise
        """
        return any(role.name == role_name and role.is_active for role in user.roles)
    
    @staticmethod
    def user_has_permission(db: Session, user: User, resource: str, action: str) -> bool:
        """Check if user has a specific permission.
        
        Args:
            db: Database session
            user: User object
            resource: Resource name (e.g., "users", "posts")
            action: Action name (e.g., "create", "read", "update", "delete")
            
        Returns:
            True if user has the permission, False otherwise
        """
        permissions = RBACService.get_user_permissions(db, user)
        return any(
            perm.resource == resource and perm.action == action
            for perm in permissions
        )
    
    @staticmethod
    def assign_roles_to_user(db: Session, user: User, role_ids: List[int]) -> User:
        """Assign roles to a user.
        
        Args:
            db: Database session
            user: User object
            role_ids: List of role IDs to assign
            
        Returns:
            Updated user object
            
        Raises:
            HTTPException: If any role ID is invalid
        """
        roles = db.query(Role).filter(Role.id.in_(role_ids)).all()
        
        if len(roles) != len(role_ids):
            found_ids = {role.id for role in roles}
            missing_ids = set(role_ids) - found_ids
            logger.warning(f"Invalid role IDs: {missing_ids}")
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail=f"Roles not found: {list(missing_ids)}"
            )
        
        user.roles = roles
        db.commit()
        db.refresh(user)
        
        logger.info(f"Roles assigned to user '{user.username}': {[r.name for r in roles]}")
        return user
    
    @staticmethod
    def create_role(db: Session, name: str, description: Optional[str] = None, permission_ids: Optional[List[int]] = None) -> Role:
        """Create a new role.
        
        Args:
            db: Database session
            name: Role name
            description: Role description
            permission_ids: Optional list of permission IDs to assign
            
        Returns:
            Created role object
            
        Raises:
            HTTPException: If role name already exists
        """
        existing_role = db.query(Role).filter(Role.name == name).first()
        if existing_role:
            logger.warning(f"Role creation failed: role '{name}' already exists")
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Role name already exists"
            )
        
        role = Role(name=name, description=description)
        db.add(role)
        db.flush()  # Flush to get the role ID
        
        if permission_ids:
            permissions = db.query(Permission).filter(Permission.id.in_(permission_ids)).all()
            if len(permissions) != len(permission_ids):
                found_ids = {p.id for p in permissions}
                missing_ids = set(permission_ids) - found_ids
                raise HTTPException(
                    status_code=status.HTTP_404_NOT_FOUND,
                    detail=f"Permissions not found: {list(missing_ids)}"
                )
            role.permissions = permissions
        
        db.commit()
        db.refresh(role)
        
        logger.info(f"Role '{name}' created successfully")
        return role
    
    @staticmethod
    def create_permission(db: Session, name: str, resource: str, action: str, description: Optional[str] = None) -> Permission:
        """Create a new permission.
        
        Args:
            db: Database session
            name: Permission name
            resource: Resource name
            action: Action name
            description: Permission description
            
        Returns:
            Created permission object
            
        Raises:
            HTTPException: If permission name already exists
        """
        existing_permission = db.query(Permission).filter(Permission.name == name).first()
        if existing_permission:
            logger.warning(f"Permission creation failed: permission '{name}' already exists")
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Permission name already exists"
            )
        
        permission = Permission(
            name=name,
            resource=resource,
            action=action,
            description=description
        )
        db.add(permission)
        db.commit()
        db.refresh(permission)
        
        logger.info(f"Permission '{name}' created successfully")
        return permission
    
    @staticmethod
    def get_all_roles(db: Session) -> List[Role]:
        """Get all active roles.
        
        Args:
            db: Database session
            
        Returns:
            List of Role objects
        """
        return db.query(Role).filter(Role.is_active == True).all()
    
    @staticmethod
    def get_all_permissions(db: Session) -> List[Permission]:
        """Get all permissions.
        
        Args:
            db: Database session
            
        Returns:
            List of Permission objects
        """
        return db.query(Permission).all()
