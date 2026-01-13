const User = require('../models/User');
const Role = require('../models/Role');
const logger = require('../utils/logger');
const { AppError } = require('../middleware/errorHandler');

/**
 * Get all users with pagination
 */
const getUsers = async (options = {}) => {
  try {
    const {
      page = 1,
      limit = 10,
      search,
      isActive,
      roleId,
      sortBy = 'createdAt',
      sortOrder = 'desc',
    } = options;

    // Build query
    const query = {};

    if (search) {
      query.$or = [
        { username: { $regex: search, $options: 'i' } },
        { email: { $regex: search, $options: 'i' } },
        { fullName: { $regex: search, $options: 'i' } },
      ];
    }

    if (isActive !== undefined) {
      query.isActive = isActive === 'true';
    }

    if (roleId) {
      query.roles = roleId;
    }

    // Calculate pagination
    const skip = (page - 1) * limit;

    // Build sort object
    const sort = {};
    sort[sortBy] = sortOrder === 'asc' ? 1 : -1;

    // Execute query
    const users = await User.find(query)
      .populate('roles', 'name description')
      .sort(sort)
      .skip(skip)
      .limit(parseInt(limit))
      .select('-password');

    const total = await User.countDocuments(query);

    return {
      users,
      pagination: {
        page: parseInt(page),
        limit: parseInt(limit),
        total,
        pages: Math.ceil(total / limit),
      },
    };
  } catch (error) {
    logger.error('Get users error:', error.message);
    throw error;
  }
};

/**
 * Get user by ID
 */
const getUserById = async (userId) => {
  try {
    const user = await User.findById(userId)
      .populate('roles', 'name description permissions')
      .select('-password');

    if (!user) {
      throw new AppError('User not found', 404);
    }

    return user;
  } catch (error) {
    logger.error('Get user by ID error:', error.message);
    throw error;
  }
};

/**
 * Update user
 */
const updateUser = async (userId, updateData, currentUser) => {
  try {
    const user = await User.findById(userId);

    if (!user) {
      throw new AppError('User not found', 404);
    }

    // Check permissions (users can update themselves, admins can update anyone)
    const isAdmin = await currentUser.hasRole('admin');
    if (user._id.toString() !== currentUser._id.toString() && !isAdmin) {
      throw new AppError('You do not have permission to update this user', 403);
    }

    // Prevent updating password through this endpoint
    delete updateData.password;

    // Update user
    Object.assign(user, updateData);
    await user.save();

    await user.populate('roles', 'name description');
    logger.info(`User updated: ${user.username} (${user._id}) by ${currentUser.username}`);

    return user;
  } catch (error) {
    logger.error('Update user error:', error.message);
    throw error;
  }
};

/**
 * Assign roles to user
 */
const assignRoles = async (userId, roleIds, currentUser) => {
  try {
    // Check if current user has permission
    const isAdmin = await currentUser.hasRole('admin');
    if (!isAdmin) {
      throw new AppError('You do not have permission to assign roles', 403);
    }

    const user = await User.findById(userId);
    if (!user) {
      throw new AppError('User not found', 404);
    }

    // Verify all role IDs exist
    const roles = await Role.find({ _id: { $in: roleIds }, isActive: true });
    if (roles.length !== roleIds.length) {
      throw new AppError('One or more roles not found or inactive', 400);
    }

    // Assign roles
    user.roles = roleIds;
    await user.save();

    await user.populate('roles', 'name description');
    logger.info(`Roles assigned to user ${user.username} (${user._id}) by ${currentUser.username}`);

    return user;
  } catch (error) {
    logger.error('Assign roles error:', error.message);
    throw error;
  }
};

/**
 * Deactivate user
 */
const deactivateUser = async (userId, currentUser) => {
  try {
    // Check if current user has permission
    const isAdmin = await currentUser.hasRole('admin');
    if (!isAdmin) {
      throw new AppError('You do not have permission to deactivate users', 403);
    }

    const user = await User.findById(userId);
    if (!user) {
      throw new AppError('User not found', 404);
    }

    user.isActive = false;
    await user.save();

    logger.info(`User deactivated: ${user.username} (${user._id}) by ${currentUser.username}`);

    return user;
  } catch (error) {
    logger.error('Deactivate user error:', error.message);
    throw error;
  }
};

module.exports = {
  getUsers,
  getUserById,
  updateUser,
  assignRoles,
  deactivateUser,
};
