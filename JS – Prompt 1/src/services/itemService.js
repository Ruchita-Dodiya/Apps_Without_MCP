const Item = require('../models/Item');
const logger = require('../utils/logger');

/**
 * Create a new item
 */
const createItem = async (itemData, userId) => {
  try {
    const item = await Item.create({
      ...itemData,
      createdBy: userId,
    });

    await item.populate('createdBy', 'username email');
    logger.info(`Item created: ${item.title} (${item._id}) by user ${userId}`);

    return item;
  } catch (error) {
    logger.error('Create item error:', error.message);
    throw error;
  }
};

/**
 * Get all items with pagination and filtering
 */
const getItems = async (options = {}) => {
  try {
    const {
      page = 1,
      limit = 10,
      category,
      inStock,
      search,
      sortBy = 'createdAt',
      sortOrder = 'desc',
    } = options;

    // Build query
    const query = {};

    if (category) {
      query.category = category;
    }

    if (inStock !== undefined) {
      query.inStock = inStock === 'true';
    }

    if (search) {
      query.$text = { $search: search };
    }

    // Calculate pagination
    const skip = (page - 1) * limit;

    // Build sort object
    const sort = {};
    sort[sortBy] = sortOrder === 'asc' ? 1 : -1;

    // Execute query
    const items = await Item.find(query)
      .populate('createdBy', 'username email')
      .sort(sort)
      .skip(skip)
      .limit(parseInt(limit));

    const total = await Item.countDocuments(query);

    return {
      items,
      pagination: {
        page: parseInt(page),
        limit: parseInt(limit),
        total,
        pages: Math.ceil(total / limit),
      },
    };
  } catch (error) {
    logger.error('Get items error:', error.message);
    throw error;
  }
};

/**
 * Get item by ID
 */
const getItemById = async (itemId) => {
  try {
    const item = await Item.findById(itemId).populate('createdBy', 'username email');

    if (!item) {
      throw new Error('Item not found');
    }

    return item;
  } catch (error) {
    logger.error('Get item by ID error:', error.message);
    throw error;
  }
};

/**
 * Update item
 */
const updateItem = async (itemId, updateData, userId, userRole) => {
  try {
    const item = await Item.findById(itemId);

    if (!item) {
      throw new Error('Item not found');
    }

    // Check if user owns the item or is admin
    if (item.createdBy.toString() !== userId.toString() && userRole !== 'admin') {
      throw new Error('You do not have permission to update this item');
    }

    // Update item
    Object.assign(item, updateData);
    await item.save();

    await item.populate('createdBy', 'username email');
    logger.info(`Item updated: ${item.title} (${item._id}) by user ${userId}`);

    return item;
  } catch (error) {
    logger.error('Update item error:', error.message);
    throw error;
  }
};

/**
 * Delete item
 */
const deleteItem = async (itemId, userId, userRole) => {
  try {
    const item = await Item.findById(itemId);

    if (!item) {
      throw new Error('Item not found');
    }

    // Check if user owns the item or is admin
    if (item.createdBy.toString() !== userId.toString() && userRole !== 'admin') {
      throw new Error('You do not have permission to delete this item');
    }

    await Item.findByIdAndDelete(itemId);
    logger.info(`Item deleted: ${item.title} (${item._id}) by user ${userId}`);

    return { message: 'Item deleted successfully' };
  } catch (error) {
    logger.error('Delete item error:', error.message);
    throw error;
  }
};

module.exports = {
  createItem,
  getItems,
  getItemById,
  updateItem,
  deleteItem,
};
