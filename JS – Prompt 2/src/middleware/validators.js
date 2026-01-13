const { body, param, query } = require('express-validator');
const { validatePasswordStrength } = require('../utils/password');

/**
 * Validation rules for user registration
 */
const validateRegister = [
  body('username')
    .trim()
    .isLength({ min: 3, max: 50 })
    .withMessage('Username must be between 3 and 50 characters')
    .matches(/^[a-zA-Z0-9_]+$/)
    .withMessage('Username can only contain letters, numbers, and underscores'),
  
  body('email')
    .trim()
    .isEmail()
    .withMessage('Please provide a valid email address')
    .normalizeEmail(),
  
  body('password')
    .custom((value) => {
      const validation = validatePasswordStrength(value);
      if (!validation.isValid) {
        throw new Error(validation.errors.join(', '));
      }
      return true;
    }),
  
  body('fullName')
    .optional()
    .trim()
    .isLength({ max: 100 })
    .withMessage('Full name cannot exceed 100 characters'),
];

/**
 * Validation rules for user login
 */
const validateLogin = [
  body('username')
    .trim()
    .notEmpty()
    .withMessage('Username is required'),
  
  body('password')
    .notEmpty()
    .withMessage('Password is required'),
];

/**
 * Validation rules for creating a role
 */
const validateCreateRole = [
  body('name')
    .trim()
    .isLength({ min: 2, max: 50 })
    .withMessage('Role name must be between 2 and 50 characters')
    .matches(/^[a-z0-9_]+$/)
    .withMessage('Role name can only contain lowercase letters, numbers, and underscores')
    .toLowerCase(),
  
  body('description')
    .optional()
    .trim()
    .isLength({ max: 500 })
    .withMessage('Description cannot exceed 500 characters'),
  
  body('permissionIds')
    .optional()
    .isArray()
    .withMessage('Permission IDs must be an array'),
  
  body('permissionIds.*')
    .optional()
    .isMongoId()
    .withMessage('Each permission ID must be a valid MongoDB ID'),
];

/**
 * Validation rules for creating a permission
 */
const validateCreatePermission = [
  body('name')
    .trim()
    .isLength({ min: 2, max: 100 })
    .withMessage('Permission name must be between 2 and 100 characters')
    .matches(/^[a-z0-9_]+$/)
    .withMessage('Permission name can only contain lowercase letters, numbers, and underscores')
    .toLowerCase(),
  
  body('description')
    .optional()
    .trim()
    .isLength({ max: 500 })
    .withMessage('Description cannot exceed 500 characters'),
  
  body('resource')
    .trim()
    .notEmpty()
    .withMessage('Resource is required')
    .toLowerCase(),
  
  body('action')
    .trim()
    .isIn(['create', 'read', 'update', 'delete', 'manage'])
    .withMessage('Action must be one of: create, read, update, delete, manage')
    .toLowerCase(),
];

/**
 * Validation rules for assigning roles to user
 */
const validateAssignRoles = [
  body('roleIds')
    .isArray({ min: 1 })
    .withMessage('At least one role ID is required'),
  
  body('roleIds.*')
    .isMongoId()
    .withMessage('Each role ID must be a valid MongoDB ID'),
];

/**
 * Validation rules for MongoDB ObjectId parameter
 */
const validateObjectId = [
  param('id')
    .isMongoId()
    .withMessage('Invalid ID format'),
];

/**
 * Validation rules for query parameters
 */
const validatePagination = [
  query('page')
    .optional()
    .isInt({ min: 1 })
    .withMessage('Page must be a positive integer'),
  
  query('limit')
    .optional()
    .isInt({ min: 1, max: 100 })
    .withMessage('Limit must be between 1 and 100'),
];

module.exports = {
  validateRegister,
  validateLogin,
  validateCreateRole,
  validateCreatePermission,
  validateAssignRoles,
  validateObjectId,
  validatePagination,
};
