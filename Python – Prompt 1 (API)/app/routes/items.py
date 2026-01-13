"""Item routes for CRUD operations."""
from typing import List
from fastapi import APIRouter, Depends, HTTPException, status, Query
from sqlalchemy.orm import Session
from app.models.database import get_db
from app.models.user import User
from app.schemas.item import ItemCreate, ItemUpdate, ItemResponse
from app.services.auth_service import AuthService
from app.services.item_service import ItemService
from app.utils.logger import logger

router = APIRouter(prefix="/items", tags=["items"])


@router.post("", response_model=ItemResponse, status_code=status.HTTP_201_CREATED)
async def create_item(
    item_data: ItemCreate,
    current_user: User = Depends(AuthService.get_current_user),
    db: Session = Depends(get_db)
):
    """Create a new item.
    
    Args:
        item_data: Item creation data
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        Created item
    """
    try:
        item = ItemService.create_item(db, item_data, current_user.id)
        return item
    except Exception as e:
        logger.error(f"Error creating item: {str(e)}")
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.get("", response_model=List[ItemResponse])
async def get_items(
    skip: int = Query(0, ge=0, description="Number of items to skip"),
    limit: int = Query(100, ge=1, le=1000, description="Maximum number of items to return"),
    current_user: User = Depends(AuthService.get_current_user),
    db: Session = Depends(get_db)
):
    """Get all items for the current user.
    
    Args:
        skip: Number of items to skip
        limit: Maximum number of items to return
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        List of items
    """
    try:
        items = ItemService.get_items(db, current_user.id, skip=skip, limit=limit)
        return items
    except Exception as e:
        logger.error(f"Error retrieving items: {str(e)}")
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.get("/{item_id}", response_model=ItemResponse)
async def get_item(
    item_id: int,
    current_user: User = Depends(AuthService.get_current_user),
    db: Session = Depends(get_db)
):
    """Get an item by ID.
    
    Args:
        item_id: Item ID
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        Item object
        
    Raises:
        HTTPException: If item not found or not owned by user
    """
    try:
        item = ItemService.get_item(db, item_id, current_user.id)
        return item
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error retrieving item {item_id}: {str(e)}")
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.put("/{item_id}", response_model=ItemResponse)
async def update_item(
    item_id: int,
    item_data: ItemUpdate,
    current_user: User = Depends(AuthService.get_current_user),
    db: Session = Depends(get_db)
):
    """Update an item.
    
    Args:
        item_id: Item ID
        item_data: Item update data
        current_user: Current authenticated user
        db: Database session
        
    Returns:
        Updated item
        
    Raises:
        HTTPException: If item not found or not owned by user
    """
    try:
        item = ItemService.update_item(db, item_id, item_data, current_user.id)
        return item
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error updating item {item_id}: {str(e)}")
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )


@router.delete("/{item_id}", status_code=status.HTTP_204_NO_CONTENT)
async def delete_item(
    item_id: int,
    current_user: User = Depends(AuthService.get_current_user),
    db: Session = Depends(get_db)
):
    """Delete an item.
    
    Args:
        item_id: Item ID
        current_user: Current authenticated user
        db: Database session
        
    Raises:
        HTTPException: If item not found or not owned by user
    """
    try:
        ItemService.delete_item(db, item_id, current_user.id)
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error deleting item {item_id}: {str(e)}")
        raise HTTPException(
            status_code=status.HTTP_500_INTERNAL_SERVER_ERROR,
            detail="Internal server error"
        )
