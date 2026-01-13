const commentService = require('../services/commentService');
const { asyncHandler } = require('../middleware/errorHandler');

/**
 * Create a new comment
 */
const createComment = asyncHandler(async (req, res) => {
  const { postId } = req.params;
  const comment = await commentService.createComment(req.body, postId, req.user._id);

  res.status(201).json({
    success: true,
    message: 'Comment created successfully',
    data: {
      comment,
    },
  });
});

/**
 * Get comments for a post
 */
const getCommentsByPost = asyncHandler(async (req, res) => {
  const { postId } = req.params;
  const { page, limit, sortBy, sortOrder } = req.query;
  
  const result = await commentService.getCommentsByPost(postId, {
    page,
    limit,
    sortBy,
    sortOrder,
  });

  res.json({
    success: true,
    data: result,
  });
});

/**
 * Delete comment
 */
const deleteComment = asyncHandler(async (req, res) => {
  const result = await commentService.deleteComment(req.params.id, req.user._id);

  res.json({
    success: true,
    message: result.message,
  });
});

module.exports = {
  createComment,
  getCommentsByPost,
  deleteComment,
};
