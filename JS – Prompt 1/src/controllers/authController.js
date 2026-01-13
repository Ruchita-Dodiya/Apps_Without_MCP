const authService = require('../services/authService');
const logger = require('../utils/logger');

/**
 * Register a new user
 */
const register = async (req, res, next) => {
  try {
    const { user, token } = await authService.register(req.body);

    res.status(201).json({
      success: true,
      message: 'User registered successfully',
      data: {
        user,
        token,
      },
    });
  } catch (error) {
    logger.error('Register controller error:', error.message);
    next(error);
  }
};

/**
 * Login user
 */
const login = async (req, res, next) => {
  try {
    const { username, password } = req.body;
    const { user, token } = await authService.login(username, password);

    res.json({
      success: true,
      message: 'Login successful',
      data: {
        user,
        token,
      },
    });
  } catch (error) {
    logger.error('Login controller error:', error.message);
    
    // Set status code based on error
    if (error.message === 'Invalid credentials' || error.message === 'User account is inactive') {
      return res.status(401).json({
        success: false,
        message: error.message,
      });
    }

    next(error);
  }
};

/**
 * Get current user profile
 */
const getProfile = async (req, res, next) => {
  try {
    const user = await authService.getProfile(req.user._id);

    res.json({
      success: true,
      data: {
        user,
      },
    });
  } catch (error) {
    logger.error('Get profile controller error:', error.message);
    next(error);
  }
};

module.exports = {
  register,
  login,
  getProfile,
};
