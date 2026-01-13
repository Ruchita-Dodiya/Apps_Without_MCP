"""Item service for CRUD operations."""
from typing import List, Optional
from sqlalchemy.orm import Session
from fastapi import HTTPException, status
from app.models.item import Item
from app.models.user import User
from app.schemas.item import ItemCreate, ItemUpdate
from app.utils.logger import logger


class ItemService:
    """Service for item CRUD operations."""
    
    @staticmethod
    def create_item(db: Session, item_data: ItemCreate, owner_id: int) -> Item:
        """Create a new item.
        
        Args:
            db: Database session
            item_data: Item creation data
            owner_id: ID of the item owner
            
        Returns:
            Created item
        """
        db_item = Item(**item_data.model_dump(), owner_id=owner_id)
        db.add(db_item)
        db.commit()
        db.refresh(db_item)
        
        logger.info(f"Item '{db_item.title}' created by user ID {owner_id}")
        return db_item
    
    @staticmethod
    def get_item(db: Session, item_id: int, user_id: int) -> Item:
        """Get an item by ID (only if owned by user).
        
        Args:
            db: Database session
            item_id: Item ID
            user_id: User ID
            
        Returns:
            Item object
            
        Raises:
            HTTPException: If item not found or not owned by user
        """
        item = db.query(Item).filter(Item.id == item_id).first()
        if not item:
            logger.warning(f"Item {item_id} not found")
            raise HTTPException(
                status_code=status.HTTP_404_NOT_FOUND,
                detail="Item not found"
            )
        
        if item.owner_id != user_id:
            logger.warning(f"User {user_id} attempted to access item {item_id} owned by {item.owner_id}")
            raise HTTPException(
                status_code=status.HTTP_403_FORBIDDEN,
                detail="Not enough permissions"
            )
        
        return item
    
    @staticmethod
    def get_items(
        db: Session,
        user_id: int,
        skip: int = 0,
        limit: int = 100
    ) -> List[Item]:
        """Get all items for a user.
        
        Args:
            db: Database session
            user_id: User ID
            skip: Number of items to skip
            limit: Maximum number of items to return
            
        Returns:
            List of items
        """
        items = db.query(Item).filter(Item.owner_id == user_id).offset(skip).limit(limit).all()
        logger.debug(f"Retrieved {len(items)} items for user {user_id}")
        return items
    
    @staticmethod
    def update_item(
        db: Session,
        item_id: int,
        item_data: ItemUpdate,
        user_id: int
    ) -> Item:
        """Update an item.
        
        Args:
            db: Database session
            item_id: Item ID
            item_data: Item update data
            user_id: User ID
            
        Returns:
            Updated item
            
        Raises:
            HTTPException: If item not found or not owned by user
        """
        item = ItemService.get_item(db, item_id, user_id)
        
        update_data = item_data.model_dump(exclude_unset=True)
        for field, value in update_data.items():
            setattr(item, field, value)
        
        db.commit()
        db.refresh(item)
        
        logger.info(f"Item {item_id} updated by user {user_id}")
        return item
    
    @staticmethod
    def delete_item(db: Session, item_id: int, user_id: int) -> None:
        """Delete an item.
        
        Args:
            db: Database session
            item_id: Item ID
            user_id: User ID
            
        Raises:
            HTTPException: If item not found or not owned by user
        """
        item = ItemService.get_item(db, item_id, user_id)
        db.delete(item)
        db.commit()
        
        logger.info(f"Item {item_id} deleted by user {user_id}")
