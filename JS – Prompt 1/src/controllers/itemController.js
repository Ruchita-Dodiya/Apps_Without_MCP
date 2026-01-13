const itemService = require('../services/itemService');
const logger = require('../utils/logger');

/**
 * Create a new item
 */
const createItem = async (req, res, next) => {
  try {
    const item = await itemService.createItem(req.body, req.user._id);

    res.status(201).json({
      success: true,
      message: 'Item created successfully',
      data: {
        item,
      },
    });
  } catch (error) {
    logger.error('Create item controller error:', error.message);
    next(error);
  }
};

/**
 * Get all items
 */
const getItems = async (req, res, next) => {
  try {
    const { page, limit, category, inStock, search, sortBy, sortOrder } = req.query;
    
    const result = await itemService.getItems({
      page,
      limit,
      category,
      inStock,
      search,
      sortBy,
      sortOrder,
    });

    res.json({
      success: true,
      data: result,
    });
  } catch (error) {
    logger.error('Get items controller error:', error.message);
    next(error);
  }
};

/**
 * Get item by ID
 */
const getItemById = async (req, res, next) => {
  try {
    const item = await itemService.getItemById(req.params.id);

    res.json({
      success: true,
      data: {
        item,
      },
    });
  } catch (error) {
    logger.error('Get item by ID controller error:', error.message);
    
    if (error.message === 'Item not found') {
      return res.status(404).json({
        success: false,
        message: error.message,
      });
    }

    next(error);
  }
};

/**
 * Update item
 */
const updateItem = async (req, res, next) => {
  try {
    const item = await itemService.updateItem(
      req.params.id,
      req.body,
      req.user._id,
      req.user.role
    );

    res.json({
      success: true,
      message: 'Item updated successfully',
      data: {
        item,
      },
    });
  } catch (error) {
    logger.error('Update item controller error:', error.message);
    
    if (error.message === 'Item not found') {
      return res.status(404).json({
        success: false,
        message: error.message,
      });
    }

    if (error.message.includes('permission')) {
      return res.status(403).json({
        success: false,
        message: error.message,
      });
    }

    next(error);
  }
};

/**
 * Delete item
 */
const deleteItem = async (req, res, next) => {
  try {
    const result = await itemService.deleteItem(
      req.params.id,
      req.user._id,
      req.user.role
    );

    res.json({
      success: true,
      message: result.message,
    });
  } catch (error) {
    logger.error('Delete item controller error:', error.message);
    
    if (error.message === 'Item not found') {
      return res.status(404).json({
        success: false,
        message: error.message,
      });
    }

    if (error.message.includes('permission')) {
      return res.status(403).json({
        success: false,
        message: error.message,
      });
    }

    next(error);
  }
};

module.exports = {
  createItem,
  getItems,
  getItemById,
  updateItem,
  deleteItem,
};
