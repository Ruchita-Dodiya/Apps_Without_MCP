const express = require('express');
const router = express.Router();
const userController = require('../controllers/userController');
const { authenticate, requireRole } = require('../middleware/auth');
const { validate } = require('../middleware/validation');
const { validateAssignRoles, validateObjectId, validatePagination } = require('../middleware/validators');

// All user routes require authentication
router.use(authenticate);

/**
 * @route   GET /api/users
 * @desc    Get all users with pagination and filtering
 * @access  Private
 */
router.get(
  '/',
  validatePagination,
  validate,
  userController.getUsers
);

/**
 * @route   GET /api/users/:id
 * @desc    Get user by ID
 * @access  Private
 */
router.get(
  '/:id',
  validateObjectId,
  validate,
  userController.getUserById
);

/**
 * @route   PUT /api/users/:id
 * @desc    Update user
 * @access  Private (Self or Admin)
 */
router.put(
  '/:id',
  validateObjectId,
  validate,
  userController.updateUser
);

/**
 * @route   POST /api/users/:id/roles
 * @desc    Assign roles to user
 * @access  Private (Admin only)
 */
router.post(
  '/:id/roles',
  validateObjectId,
  validateAssignRoles,
  validate,
  requireRole('admin'),
  userController.assignRoles
);

/**
 * @route   DELETE /api/users/:id
 * @desc    Deactivate user
 * @access  Private (Admin only)
 */
router.delete(
  '/:id',
  validateObjectId,
  validate,
  requireRole('admin'),
  userController.deactivateUser
);

module.exports = router;
