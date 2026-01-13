const express = require('express');
const router = express.Router();
const commentController = require('../controllers/commentController');
const { authenticate, optionalAuth } = require('../middleware/auth');
const { validate } = require('../middleware/validation');
const {
  validateCreateComment,
  validateObjectId,
  validatePagination,
} = require('../middleware/validators');

/**
 * @route   POST /api/posts/:postId/comments
 * @desc    Create a new comment on a post
 * @access  Private
 */
router.post(
  '/:postId/comments',
  authenticate,
  validateObjectId,
  validateCreateComment,
  validate,
  commentController.createComment
);

/**
 * @route   GET /api/posts/:postId/comments
 * @desc    Get comments for a post
 * @access  Public
 */
router.get(
  '/:postId/comments',
  optionalAuth,
  validateObjectId,
  validatePagination,
  validate,
  commentController.getCommentsByPost
);

/**
 * @route   DELETE /api/comments/:id
 * @desc    Delete comment
 * @access  Private (Owner only)
 */
router.delete(
  '/:id',
  authenticate,
  validateObjectId,
  validate,
  commentController.deleteComment
);

module.exports = router;
