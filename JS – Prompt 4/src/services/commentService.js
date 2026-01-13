const Comment = require('../models/Comment');
const Post = require('../models/Post');
const logger = require('../utils/logger');
const { AppError } = require('../middleware/errorHandler');

/**
 * Create a new comment
 */
const createComment = async (commentData, postId, authorId) => {
  try {
    // Verify post exists
    const post = await Post.findById(postId);
    if (!post) {
      throw new AppError('Post not found', 404);
    }

    const comment = await Comment.create({
      ...commentData,
      post: postId,
      author: authorId,
    });

    await comment.populate('author', 'username email fullName');
    logger.info(`Comment created on post ${postId} (${comment._id}) by user ${authorId}`);

    return comment;
  } catch (error) {
    logger.error('Create comment error:', error.message);
    throw error;
  }
};

/**
 * Get comments for a post
 */
const getCommentsByPost = async (postId, options = {}) => {
  try {
    const {
      page = 1,
      limit = 20,
      sortBy = 'createdAt',
      sortOrder = 'desc',
    } = options;

    // Verify post exists
    const post = await Post.findById(postId);
    if (!post) {
      throw new AppError('Post not found', 404);
    }

    // Build query
    const query = { post: postId, isActive: true };

    // Calculate pagination
    const skip = (page - 1) * limit;

    // Build sort object
    const sort = {};
    sort[sortBy] = sortOrder === 'asc' ? 1 : -1;

    // Execute query
    const comments = await Comment.find(query)
      .populate('author', 'username email fullName')
      .sort(sort)
      .skip(skip)
      .limit(parseInt(limit));

    const total = await Comment.countDocuments(query);

    return {
      comments,
      pagination: {
        page: parseInt(page),
        limit: parseInt(limit),
        total,
        pages: Math.ceil(total / limit),
      },
    };
  } catch (error) {
    logger.error('Get comments error:', error.message);
    throw error;
  }
};

/**
 * Delete comment
 */
const deleteComment = async (commentId, userId) => {
  try {
    const comment = await Comment.findById(commentId);

    if (!comment) {
      throw new AppError('Comment not found', 404);
    }

    // Check if user owns the comment
    if (comment.author.toString() !== userId.toString()) {
      throw new AppError('You do not have permission to delete this comment', 403);
    }

    // Soft delete
    comment.isActive = false;
    await comment.save();

    logger.info(`Comment deleted: ${commentId} by user ${userId}`);

    return { message: 'Comment deleted successfully' };
  } catch (error) {
    logger.error('Delete comment error:', error.message);
    throw error;
  }
};

module.exports = {
  createComment,
  getCommentsByPost,
  deleteComment,
};
