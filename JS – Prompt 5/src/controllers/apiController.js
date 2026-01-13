const externalApiService = require('../services/externalApiService');
const { asyncHandler } = require('../middleware/errorHandler');

/**
 * Get all posts
 */
const getPosts = asyncHandler(async (req, res) => {
  const { userId, limit, offset } = req.query;
  
  const posts = await externalApiService.getPosts({
    userId: userId ? parseInt(userId) : undefined,
    limit: limit ? parseInt(limit) : undefined,
    offset: offset ? parseInt(offset) : undefined,
  });

  res.json({
    success: true,
    data: {
      posts: Array.isArray(posts) ? posts : [posts],
      count: Array.isArray(posts) ? posts.length : 1,
    },
  });
});

/**
 * Get post by ID
 */
const getPostById = asyncHandler(async (req, res) => {
  const postId = parseInt(req.params.id);
  
  if (isNaN(postId)) {
    return res.status(400).json({
      success: false,
      message: 'Invalid post ID',
    });
  }

  const post = await externalApiService.getPostById(postId);

  res.json({
    success: true,
    data: {
      post,
    },
  });
});

/**
 * Get all users
 */
const getUsers = asyncHandler(async (req, res) => {
  const users = await externalApiService.getUsers();

  res.json({
    success: true,
    data: {
      users: Array.isArray(users) ? users : [users],
      count: Array.isArray(users) ? users.length : 1,
    },
  });
});

/**
 * Get user by ID
 */
const getUserById = asyncHandler(async (req, res) => {
  const userId = parseInt(req.params.id);
  
  if (isNaN(userId)) {
    return res.status(400).json({
      success: false,
      message: 'Invalid user ID',
    });
  }

  const user = await externalApiService.getUserById(userId);

  res.json({
    success: true,
    data: {
      user,
    },
  });
});

/**
 * Get comments for a post
 */
const getCommentsByPost = asyncHandler(async (req, res) => {
  const postId = parseInt(req.params.postId);
  
  if (isNaN(postId)) {
    return res.status(400).json({
      success: false,
      message: 'Invalid post ID',
    });
  }

  const comments = await externalApiService.getCommentsByPost(postId);

  res.json({
    success: true,
    data: {
      comments: Array.isArray(comments) ? comments : [comments],
      count: Array.isArray(comments) ? comments.length : 1,
      postId,
    },
  });
});

/**
 * Create a post
 */
const createPost = asyncHandler(async (req, res) => {
  const { title, body, userId } = req.body;

  if (!title || !body || !userId) {
    return res.status(400).json({
      success: false,
      message: 'Title, body, and userId are required',
    });
  }

  const post = await externalApiService.createPost({
    title,
    body,
    userId: parseInt(userId),
  });

  res.status(201).json({
    success: true,
    message: 'Post created successfully',
    data: {
      post,
    },
  });
});

/**
 * Update a post
 */
const updatePost = asyncHandler(async (req, res) => {
  const postId = parseInt(req.params.id);
  
  if (isNaN(postId)) {
    return res.status(400).json({
      success: false,
      message: 'Invalid post ID',
    });
  }

  const post = await externalApiService.updatePost(postId, req.body);

  res.json({
    success: true,
    message: 'Post updated successfully',
    data: {
      post,
    },
  });
});

/**
 * Delete a post
 */
const deletePost = asyncHandler(async (req, res) => {
  const postId = parseInt(req.params.id);
  
  if (isNaN(postId)) {
    return res.status(400).json({
      success: false,
      message: 'Invalid post ID',
    });
  }

  const result = await externalApiService.deletePost(postId);

  res.json({
    success: true,
    message: result.message,
  });
});

/**
 * Get circuit breaker status
 */
const getCircuitBreakerStatus = asyncHandler(async (req, res) => {
  const status = externalApiService.getCircuitBreakerStatus();

  res.json({
    success: true,
    data: {
      circuitBreaker: status,
    },
  });
});

module.exports = {
  getPosts,
  getPostById,
  getUsers,
  getUserById,
  getCommentsByPost,
  createPost,
  updatePost,
  deletePost,
  getCircuitBreakerStatus,
};
