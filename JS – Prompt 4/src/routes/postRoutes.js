const express = require('express');
const router = express.Router();
const postController = require('../controllers/postController');
const { authenticate, optionalAuth } = require('../middleware/auth');
const { validate } = require('../middleware/validation');
const {
  validateCreatePost,
  validateUpdatePost,
  validateObjectId,
  validatePagination,
} = require('../middleware/validators');

/**
 * @route   POST /api/posts
 * @desc    Create a new post
 * @access  Private
 */
router.post(
  '/',
  authenticate,
  validateCreatePost,
  validate,
  postController.createPost
);

/**
 * @route   GET /api/posts
 * @desc    Get all posts with pagination and filtering
 * @access  Public (optional auth for personalized results)
 */
router.get(
  '/',
  optionalAuth,
  validatePagination,
  validate,
  postController.getPosts
);

/**
 * @route   GET /api/posts/:id
 * @desc    Get post by ID
 * @access  Public
 */
router.get(
  '/:id',
  optionalAuth,
  validateObjectId,
  validate,
  postController.getPostById
);

/**
 * @route   PUT /api/posts/:id
 * @desc    Update post
 * @access  Private (Owner only)
 */
router.put(
  '/:id',
  authenticate,
  validateObjectId,
  validateUpdatePost,
  validate,
  postController.updatePost
);

/**
 * @route   DELETE /api/posts/:id
 * @desc    Delete post
 * @access  Private (Owner only)
 */
router.delete(
  '/:id',
  authenticate,
  validateObjectId,
  validate,
  postController.deletePost
);

module.exports = router;
