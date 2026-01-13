const User = require('../models/User');
const { generateToken } = require('../utils/jwt');
const { comparePassword } = require('../utils/password');
const logger = require('../utils/logger');

/**
 * Register a new user
 */
const register = async (userData) => {
  try {
    // Check if user already exists
    const existingUser = await User.findOne({
      $or: [
        { username: userData.username },
        { email: userData.email },
      ],
    });

    if (existingUser) {
      const field = existingUser.username === userData.username ? 'username' : 'email';
      throw new Error(`${field} already exists`);
    }

    // Create user
    const user = await User.create(userData);
    logger.info(`User registered: ${user.username} (${user._id})`);

    // Generate token
    const token = generateToken({ userId: user._id, username: user.username });

    return {
      user,
      token,
    };
  } catch (error) {
    logger.error('Registration error:', error.message);
    throw error;
  }
};

/**
 * Login user
 */
const login = async (username, password) => {
  try {
    // Find user and include password
    const user = await User.findOne({ username }).select('+password');

    if (!user) {
      throw new Error('Invalid credentials');
    }

    // Check if user is active
    if (!user.isActive) {
      throw new Error('User account is inactive');
    }

    // Verify password
    const isPasswordValid = await comparePassword(password, user.password);

    if (!isPasswordValid) {
      throw new Error('Invalid credentials');
    }

    logger.info(`User logged in: ${user.username} (${user._id})`);

    // Generate token
    const token = generateToken({ userId: user._id, username: user.username });

    return {
      user: user.toJSON(),
      token,
    };
  } catch (error) {
    logger.error('Login error:', error.message);
    throw error;
  }
};

/**
 * Get current user profile
 */
const getProfile = async (userId) => {
  try {
    const user = await User.findById(userId);

    if (!user) {
      throw new Error('User not found');
    }

    return user;
  } catch (error) {
    logger.error('Get profile error:', error.message);
    throw error;
  }
};

module.exports = {
  register,
  login,
  getProfile,
};
