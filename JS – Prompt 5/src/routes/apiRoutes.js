const express = require('express');
const router = express.Router();
const apiController = require('../controllers/apiController');

/**
 * @route   GET /api/posts
 * @desc    Get all posts from external API
 * @access  Public
 */
router.get('/posts', apiController.getPosts);

/**
 * @route   GET /api/posts/:id
 * @desc    Get post by ID from external API
 * @access  Public
 */
router.get('/posts/:id', apiController.getPostById);

/**
 * @route   POST /api/posts
 * @desc    Create a post in external API
 * @access  Public
 */
router.post('/posts', apiController.createPost);

/**
 * @route   PUT /api/posts/:id
 * @desc    Update a post in external API
 * @access  Public
 */
router.put('/posts/:id', apiController.updatePost);

/**
 * @route   DELETE /api/posts/:id
 * @desc    Delete a post from external API
 * @access  Public
 */
router.delete('/posts/:id', apiController.deletePost);

/**
 * @route   GET /api/users
 * @desc    Get all users from external API
 * @access  Public
 */
router.get('/users', apiController.getUsers);

/**
 * @route   GET /api/users/:id
 * @desc    Get user by ID from external API
 * @access  Public
 */
router.get('/users/:id', apiController.getUserById);

/**
 * @route   GET /api/posts/:postId/comments
 * @desc    Get comments for a post from external API
 * @access  Public
 */
router.get('/posts/:postId/comments', apiController.getCommentsByPost);

/**
 * @route   GET /api/health/circuit-breaker
 * @desc    Get circuit breaker status
 * @access  Public
 */
router.get('/health/circuit-breaker', apiController.getCircuitBreakerStatus);

module.exports = router;
