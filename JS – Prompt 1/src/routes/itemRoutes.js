const express = require('express');
const router = express.Router();
const itemController = require('../controllers/itemController');
const { authenticate, authorize } = require('../middleware/auth');
const { validate } = require('../middleware/validation');
const {
  validateCreateItem,
  validateUpdateItem,
  validateObjectId,
  validatePagination,
} = require('../middleware/validators');

// All item routes require authentication
router.use(authenticate);

/**
 * @route   POST /api/items
 * @desc    Create a new item
 * @access  Private
 */
router.post(
  '/',
  validateCreateItem,
  validate,
  itemController.createItem
);

/**
 * @route   GET /api/items
 * @desc    Get all items with pagination and filtering
 * @access  Private
 */
router.get(
  '/',
  validatePagination,
  validate,
  itemController.getItems
);

/**
 * @route   GET /api/items/:id
 * @desc    Get item by ID
 * @access  Private
 */
router.get(
  '/:id',
  validateObjectId,
  validate,
  itemController.getItemById
);

/**
 * @route   PUT /api/items/:id
 * @desc    Update item
 * @access  Private (Owner or Admin)
 */
router.put(
  '/:id',
  validateObjectId,
  validateUpdateItem,
  validate,
  itemController.updateItem
);

/**
 * @route   DELETE /api/items/:id
 * @desc    Delete item
 * @access  Private (Owner or Admin)
 */
router.delete(
  '/:id',
  validateObjectId,
  validate,
  itemController.deleteItem
);

module.exports = router;
