const postService = require('../services/postService');
const { asyncHandler } = require('../middleware/errorHandler');

/**
 * Create a new post
 */
const createPost = asyncHandler(async (req, res) => {
  const post = await postService.createPost(req.body, req.user._id);

  res.status(201).json({
    success: true,
    message: 'Post created successfully',
    data: {
      post,
    },
  });
});

/**
 * Get all posts
 */
const getPosts = asyncHandler(async (req, res) => {
  const { page, limit, authorId, tag, search, publishedOnly, sortBy, sortOrder } = req.query;
  
  const result = await postService.getPosts({
    page,
    limit,
    authorId,
    tag,
    search,
    publishedOnly: publishedOnly !== 'false',
    sortBy,
    sortOrder,
  });

  res.json({
    success: true,
    data: result,
  });
});

/**
 * Get post by ID
 */
const getPostById = asyncHandler(async (req, res) => {
  const post = await postService.getPostById(req.params.id);

  res.json({
    success: true,
    data: {
      post,
    },
  });
});

/**
 * Update post
 */
const updatePost = asyncHandler(async (req, res) => {
  const post = await postService.updatePost(req.params.id, req.body, req.user._id);

  res.json({
    success: true,
    message: 'Post updated successfully',
    data: {
      post,
    },
  });
});

/**
 * Delete post
 */
const deletePost = asyncHandler(async (req, res) => {
  const result = await postService.deletePost(req.params.id, req.user._id);

  res.json({
    success: true,
    message: result.message,
  });
});

module.exports = {
  createPost,
  getPosts,
  getPostById,
  updatePost,
  deletePost,
};
