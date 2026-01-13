const User = require('../models/User');
const { generateAccessToken, generateRefreshToken } = require('../utils/jwt');
const { comparePassword } = require('../utils/password');
const logger = require('../utils/logger');
const { AppError } = require('../middleware/errorHandler');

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
      throw new AppError(`${field} already exists`, 400);
    }

    // Create user
    const user = await User.create(userData);
    logger.info(`User registered: ${user.username} (${user._id})`);

    // Generate tokens
    const accessToken = generateAccessToken({ userId: user._id, username: user.username });
    const refreshToken = generateRefreshToken({ userId: user._id, username: user.username });

    return {
      user,
      accessToken,
      refreshToken,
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
      throw new AppError('Invalid credentials', 401);
    }

    // Check if user is active
    if (!user.isActive) {
      throw new AppError('User account is inactive', 403);
    }

    // Verify password
    const isPasswordValid = await comparePassword(password, user.password);

    if (!isPasswordValid) {
      throw new AppError('Invalid credentials', 401);
    }

    // Update last login
    user.lastLogin = new Date();
    await user.save();

    logger.info(`User logged in: ${user.username} (${user._id})`);

    // Generate tokens
    const accessToken = generateAccessToken({ userId: user._id, username: user.username });
    const refreshToken = generateRefreshToken({ userId: user._id, username: user.username });

    return {
      user: user.toJSON(),
      accessToken,
      refreshToken,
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
    const user = await User.findById(userId).populate('roles', 'name description permissions');

    if (!user) {
      throw new AppError('User not found', 404);
    }

    return user;
  } catch (error) {
    logger.error('Get profile error:', error.message);
    throw error;
  }
};

/**
 * Refresh access token
 */
const refreshToken = async (refreshTokenString) => {
  try {
    const { verifyToken } = require('../utils/jwt');
    const decoded = verifyToken(refreshTokenString, 'refresh');

    const user = await User.findById(decoded.userId);
    if (!user || !user.isActive) {
      throw new AppError('User not found or inactive', 401);
    }

    const accessToken = generateAccessToken({ userId: user._id, username: user.username });

    return { accessToken };
  } catch (error) {
    logger.error('Refresh token error:', error.message);
    throw new AppError('Invalid or expired refresh token', 401);
  }
};

module.exports = {
  register,
  login,
  getProfile,
  refreshToken,
};
