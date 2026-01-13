const { verifyToken } = require('../utils/jwt');
const User = require('../models/User');
const logger = require('../utils/logger');

/**
 * Authentication middleware
 * Verifies JWT token and attaches user to request
 */
const authenticate = async (req, res, next) => {
  try {
    // Get token from header
    const authHeader = req.headers.authorization;
    
    if (!authHeader || !authHeader.startsWith('Bearer ')) {
      return res.status(401).json({
        success: false,
        message: 'Authentication required. Please provide a valid token.',
      });
    }

    // Extract token
    const token = authHeader.substring(7);

    // Verify token
    let decoded;
    try {
      decoded = verifyToken(token, 'access');
    } catch (error) {
      return res.status(401).json({
        success: false,
        message: error.message || 'Invalid or expired token.',
      });
    }

    // Get user from database with roles populated
    const user = await User.findById(decoded.userId)
      .select('-password')
      .populate('roles', 'name description permissions');
    
    if (!user) {
      return res.status(401).json({
        success: false,
        message: 'User not found.',
      });
    }

    if (!user.isActive) {
      return res.status(403).json({
        success: false,
        message: 'User account is inactive.',
      });
    }

    // Attach user to request
    req.user = user;
    logger.debug(`User authenticated: ${user.username} (${user._id})`);
    next();
  } catch (error) {
    logger.error('Authentication error:', error.message);
    res.status(500).json({
      success: false,
      message: 'Authentication error.',
    });
  }
};

/**
 * Authorization middleware - Check if user has required permission
 * @param {string} permissionName - Required permission name
 */
const requirePermission = (permissionName) => {
  return async (req, res, next) => {
    try {
      if (!req.user) {
        return res.status(401).json({
          success: false,
          message: 'Authentication required.',
        });
      }

      // Populate roles and permissions
      await req.user.populate({
        path: 'roles',
        populate: {
          path: 'permissions',
        },
      });

      // Check if user has the permission
      const hasPermission = await req.user.hasPermission(permissionName);

      if (!hasPermission) {
        logger.warn(
          `Permission denied: User ${req.user.username} attempted to access resource requiring permission: ${permissionName}`
        );
        return res.status(403).json({
          success: false,
          message: `You do not have permission: ${permissionName}`,
        });
      }

      next();
    } catch (error) {
      logger.error('Permission check error:', error.message);
      res.status(500).json({
        success: false,
        message: 'Authorization error.',
      });
    }
  };
};

/**
 * Authorization middleware - Check if user has required role
 * @param {...string} roleNames - Required role names (user must have at least one)
 */
const requireRole = (...roleNames) => {
  return async (req, res, next) => {
    try {
      if (!req.user) {
        return res.status(401).json({
          success: false,
          message: 'Authentication required.',
        });
      }

      // Populate roles
      await req.user.populate('roles');

      // Check if user has at least one of the required roles
      const hasRole = roleNames.some(roleName => 
        req.user.roles.some(role => role.name === roleName && role.isActive)
      );

      if (!hasRole) {
        logger.warn(
          `Role denied: User ${req.user.username} attempted to access resource requiring roles: ${roleNames.join(', ')}`
        );
        return res.status(403).json({
          success: false,
          message: `You do not have the required role. Required: ${roleNames.join(' or ')}`,
        });
      }

      next();
    } catch (error) {
      logger.error('Role check error:', error.message);
      res.status(500).json({
        success: false,
        message: 'Authorization error.',
      });
    }
  };
};

module.exports = {
  authenticate,
  requirePermission,
  requireRole,
};
