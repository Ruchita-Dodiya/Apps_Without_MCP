const HttpClient = require('./httpClient');
const config = require('../config/config');
const logger = require('../utils/logger');
const { AppError } = require('../middleware/errorHandler');

/**
 * External API Service
 * Handles all interactions with external APIs
 */
class ExternalApiService {
  constructor() {
    this.httpClient = new HttpClient(config.externalApiBaseUrl);
  }

  /**
   * Get all posts from external API
   */
  async getPosts(options = {}) {
    try {
      const { userId, limit, offset } = options;
      let url = '/posts';
      
      const params = {};
      if (userId) params.userId = userId;
      if (limit) params._limit = limit;
      if (offset) params._start = offset;
      
      const posts = await this.httpClient.get(url, { params });
      logger.info(`Retrieved ${Array.isArray(posts) ? posts.length : 1} post(s) from external API`);
      return posts;
    } catch (error) {
      logger.error('Error fetching posts from external API:', error.message);
      throw this.handleError(error, 'Failed to fetch posts');
    }
  }

  /**
   * Get a single post by ID from external API
   */
  async getPostById(postId) {
    try {
      const post = await this.httpClient.get(`/posts/${postId}`);
      logger.info(`Retrieved post ${postId} from external API`);
      return post;
    } catch (error) {
      logger.error(`Error fetching post ${postId} from external API:`, error.message);
      throw this.handleError(error, `Failed to fetch post ${postId}`);
    }
  }

  /**
   * Get all users from external API
   */
  async getUsers() {
    try {
      const users = await this.httpClient.get('/users');
      logger.info(`Retrieved ${Array.isArray(users) ? users.length : 1} user(s) from external API`);
      return users;
    } catch (error) {
      logger.error('Error fetching users from external API:', error.message);
      throw this.handleError(error, 'Failed to fetch users');
    }
  }

  /**
   * Get a single user by ID from external API
   */
  async getUserById(userId) {
    try {
      const user = await this.httpClient.get(`/users/${userId}`);
      logger.info(`Retrieved user ${userId} from external API`);
      return user;
    } catch (error) {
      logger.error(`Error fetching user ${userId} from external API:`, error.message);
      throw this.handleError(error, `Failed to fetch user ${userId}`);
    }
  }

  /**
   * Get comments for a post from external API
   */
  async getCommentsByPost(postId) {
    try {
      const comments = await this.httpClient.get('/comments', {
        params: { postId },
      });
      logger.info(`Retrieved ${Array.isArray(comments) ? comments.length : 1} comment(s) for post ${postId} from external API`);
      return comments;
    } catch (error) {
      logger.error(`Error fetching comments for post ${postId} from external API:`, error.message);
      throw this.handleError(error, `Failed to fetch comments for post ${postId}`);
    }
  }

  /**
   * Create a post in external API
   */
  async createPost(postData) {
    try {
      const post = await this.httpClient.post('/posts', postData);
      logger.info(`Created post in external API: ${post.id}`);
      return post;
    } catch (error) {
      logger.error('Error creating post in external API:', error.message);
      throw this.handleError(error, 'Failed to create post');
    }
  }

  /**
   * Update a post in external API
   */
  async updatePost(postId, postData) {
    try {
      const post = await this.httpClient.put(`/posts/${postId}`, postData);
      logger.info(`Updated post ${postId} in external API`);
      return post;
    } catch (error) {
      logger.error(`Error updating post ${postId} in external API:`, error.message);
      throw this.handleError(error, `Failed to update post ${postId}`);
    }
  }

  /**
   * Delete a post from external API
   */
  async deletePost(postId) {
    try {
      await this.httpClient.delete(`/posts/${postId}`);
      logger.info(`Deleted post ${postId} from external API`);
      return { message: 'Post deleted successfully' };
    } catch (error) {
      logger.error(`Error deleting post ${postId} from external API:`, error.message);
      throw this.handleError(error, `Failed to delete post ${postId}`);
    }
  }

  /**
   * Handle and transform external API errors
   * @param {Error} error - Error from HTTP client
   * @param {string} defaultMessage - Default error message
   * @returns {AppError} Transformed error
   */
  handleError(error, defaultMessage) {
    // Circuit breaker error
    if (error.message && error.message.includes('Circuit breaker')) {
      return new AppError(error.message, 503);
    }

    // Network/timeout errors
    if (error.code === 'ECONNABORTED' || error.code === 'ETIMEDOUT') {
      return new AppError('External API request timeout', 504);
    }

    if (error.code === 'ECONNREFUSED' || error.code === 'ENOTFOUND') {
      return new AppError('External API unavailable', 503);
    }

    // HTTP errors
    if (error.response) {
      const status = error.response.status;
      const message = error.response.data?.message || defaultMessage;
      
      // Map HTTP status codes
      if (status === 404) {
        return new AppError('Resource not found', 404);
      }
      
      if (status === 401 || status === 403) {
        return new AppError('Unauthorized access to external API', 502);
      }
      
      if (status >= 500) {
        return new AppError('External API server error', 502);
      }
      
      return new AppError(message, status);
    }

    // Unknown errors
    return new AppError(defaultMessage || 'External API error', 502);
  }

  /**
   * Get circuit breaker status
   */
  getCircuitBreakerStatus() {
    return this.httpClient.getCircuitBreakerStatus();
  }
}

// Singleton instance
const externalApiService = new ExternalApiService();

module.exports = externalApiService;
