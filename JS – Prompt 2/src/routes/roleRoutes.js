const express = require('express');
const router = express.Router();
const roleController = require('../controllers/roleController');
const { authenticate, requireRole } = require('../middleware/auth');
const { validate } = require('../middleware/validation');
const { validateCreateRole, validateObjectId } = require('../middleware/validators');

// All role routes require authentication and admin role
router.use(authenticate);
router.use(requireRole('admin'));

/**
 * @route   GET /api/roles
 * @desc    Get all roles
 * @access  Private (Admin)
 */
router.get('/', roleController.getRoles);

/**
 * @route   GET /api/roles/:id
 * @desc    Get role by ID
 * @access  Private (Admin)
 */
router.get(
  '/:id',
  validateObjectId,
  validate,
  roleController.getRoleById
);

/**
 * @route   POST /api/roles
 * @desc    Create a new role
 * @access  Private (Admin)
 */
router.post(
  '/',
  validateCreateRole,
  validate,
  roleController.createRole
);

/**
 * @route   PUT /api/roles/:id
 * @desc    Update role
 * @access  Private (Admin)
 */
router.put(
  '/:id',
  validateObjectId,
  validateCreateRole,
  validate,
  roleController.updateRole
);

/**
 * @route   DELETE /api/roles/:id
 * @desc    Delete role
 * @access  Private (Admin)
 */
router.delete(
  '/:id',
  validateObjectId,
  validate,
  roleController.deleteRole
);

module.exports = router;
