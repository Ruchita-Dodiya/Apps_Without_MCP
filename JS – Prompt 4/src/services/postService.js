const Post = require('../models/Post');
const logger = require('../utils/logger');
const { AppError } = require('../middleware/errorHandler');

/**
 * Create a new post
 */
const createPost = async (postData, authorId) => {
  try {
    const post = await Post.create({
      ...postData,
      author: authorId,
    });

    await post.populate('author', 'username email fullName');
    logger.info(`Post created: ${post.title} (${post._id}) by user ${authorId}`);

    return post;
  } catch (error) {
    logger.error('Create post error:', error.message);
    throw error;
  }
};

/**
 * Get all posts with pagination and filtering
 */
const getPosts = async (options = {}) => {
  try {
    const {
      page = 1,
      limit = 10,
      authorId,
      tag,
      search,
      publishedOnly = true,
      sortBy = 'createdAt',
      sortOrder = 'desc',
    } = options;

    // Build query
    const query = {};

    if (publishedOnly) {
      query.isPublished = true;
    }

    if (authorId) {
      query.author = authorId;
    }

    if (tag) {
      query.tags = tag;
    }

    if (search) {
      query.$or = [
        { title: { $regex: search, $options: 'i' } },
        { content: { $regex: search, $options: 'i' } },
      ];
    }

    // Calculate pagination
    const skip = (page - 1) * limit;

    // Build sort object
    const sort = {};
    sort[sortBy] = sortOrder === 'asc' ? 1 : -1;

    // Execute query
    const posts = await Post.find(query)
      .populate('author', 'username email fullName')
      .sort(sort)
      .skip(skip)
      .limit(parseInt(limit));

    const total = await Post.countDocuments(query);

    return {
      posts,
      pagination: {
        page: parseInt(page),
        limit: parseInt(limit),
        total,
        pages: Math.ceil(total / limit),
      },
    };
  } catch (error) {
    logger.error('Get posts error:', error.message);
    throw error;
  }
};

/**
 * Get post by ID
 */
const getPostById = async (postId) => {
  try {
    const post = await Post.findById(postId).populate('author', 'username email fullName');

    if (!post) {
      throw new AppError('Post not found', 404);
    }

    // Increment views
    post.views += 1;
    await post.save();

    return post;
  } catch (error) {
    logger.error('Get post by ID error:', error.message);
    throw error;
  }
};

/**
 * Update post
 */
const updatePost = async (postId, updateData, userId) => {
  try {
    const post = await Post.findById(postId);

    if (!post) {
      throw new AppError('Post not found', 404);
    }

    // Check if user owns the post
    if (post.author.toString() !== userId.toString()) {
      throw new AppError('You do not have permission to update this post', 403);
    }

    // Update post
    Object.assign(post, updateData);
    await post.save();

    await post.populate('author', 'username email fullName');
    logger.info(`Post updated: ${post.title} (${post._id}) by user ${userId}`);

    return post;
  } catch (error) {
    logger.error('Update post error:', error.message);
    throw error;
  }
};

/**
 * Delete post
 */
const deletePost = async (postId, userId) => {
  try {
    const post = await Post.findById(postId);

    if (!post) {
      throw new AppError('Post not found', 404);
    }

    // Check if user owns the post
    if (post.author.toString() !== userId.toString()) {
      throw new AppError('You do not have permission to delete this post', 403);
    }

    await Post.findByIdAndDelete(postId);
    logger.info(`Post deleted: ${post.title} (${postId}) by user ${userId}`);

    return { message: 'Post deleted successfully' };
  } catch (error) {
    logger.error('Delete post error:', error.message);
    throw error;
  }
};

module.exports = {
  createPost,
  getPosts,
  getPostById,
  updatePost,
  deletePost,
};
