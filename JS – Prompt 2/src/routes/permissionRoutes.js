const express = require('express');
const router = express.Router();
const permissionController = require('../controllers/permissionController');
const { authenticate, requireRole } = require('../middleware/auth');
const { validate } = require('../middleware/validation');
const { validateCreatePermission, validateObjectId } = require('../middleware/validators');

// All permission routes require authentication and admin role
router.use(authenticate);
router.use(requireRole('admin'));

/**
 * @route   GET /api/permissions
 * @desc    Get all permissions
 * @access  Private (Admin)
 */
router.get('/', permissionController.getPermissions);

/**
 * @route   GET /api/permissions/:id
 * @desc    Get permission by ID
 * @access  Private (Admin)
 */
router.get(
  '/:id',
  validateObjectId,
  validate,
  permissionController.getPermissionById
);

/**
 * @route   POST /api/permissions
 * @desc    Create a new permission
 * @access  Private (Admin)
 */
router.post(
  '/',
  validateCreatePermission,
  validate,
  permissionController.createPermission
);

/**
 * @route   PUT /api/permissions/:id
 * @desc    Update permission
 * @access  Private (Admin)
 */
router.put(
  '/:id',
  validateObjectId,
  validateCreatePermission,
  validate,
  permissionController.updatePermission
);

/**
 * @route   DELETE /api/permissions/:id
 * @desc    Delete permission
 * @access  Private (Admin)
 */
router.delete(
  '/:id',
  validateObjectId,
  validate,
  permissionController.deletePermission
);

module.exports = router;
