const Permission = require('../models/Permission');
const logger = require('../utils/logger');
const { AppError } = require('../middleware/errorHandler');

/**
 * Get all permissions
 */
const getPermissions = async (options = {}) => {
  try {
    const { resource, action, isActive, search } = options;

    const query = {};

    if (resource) {
      query.resource = resource.toLowerCase();
    }

    if (action) {
      query.action = action.toLowerCase();
    }

    if (isActive !== undefined) {
      query.isActive = isActive === 'true';
    }

    if (search) {
      query.$or = [
        { name: { $regex: search, $options: 'i' } },
        { description: { $regex: search, $options: 'i' } },
        { resource: { $regex: search, $options: 'i' } },
      ];
    }

    const permissions = await Permission.find(query).sort({ resource: 1, action: 1 });

    return { permissions };
  } catch (error) {
    logger.error('Get permissions error:', error.message);
    throw error;
  }
};

/**
 * Get permission by ID
 */
const getPermissionById = async (permissionId) => {
  try {
    const permission = await Permission.findById(permissionId);

    if (!permission) {
      throw new AppError('Permission not found', 404);
    }

    return permission;
  } catch (error) {
    logger.error('Get permission by ID error:', error.message);
    throw error;
  }
};

/**
 * Create a new permission
 */
const createPermission = async (permissionData) => {
  try {
    // Check if permission already exists
    const existingPermission = await Permission.findOne({ name: permissionData.name });
    if (existingPermission) {
      throw new AppError('Permission already exists', 400);
    }

    const permission = await Permission.create({
      name: permissionData.name,
      description: permissionData.description,
      resource: permissionData.resource.toLowerCase(),
      action: permissionData.action.toLowerCase(),
    });

    logger.info(`Permission created: ${permission.name} (${permission._id})`);

    return permission;
  } catch (error) {
    logger.error('Create permission error:', error.message);
    throw error;
  }
};

/**
 * Update permission
 */
const updatePermission = async (permissionId, updateData) => {
  try {
    const permission = await Permission.findById(permissionId);
    if (!permission) {
      throw new AppError('Permission not found', 404);
    }

    // If updating name, check for duplicates
    if (updateData.name && updateData.name !== permission.name) {
      const existingPermission = await Permission.findOne({ name: updateData.name });
      if (existingPermission) {
        throw new AppError('Permission name already exists', 400);
      }
    }

    // Normalize resource and action if provided
    if (updateData.resource) {
      updateData.resource = updateData.resource.toLowerCase();
    }
    if (updateData.action) {
      updateData.action = updateData.action.toLowerCase();
    }

    Object.assign(permission, updateData);
    await permission.save();

    logger.info(`Permission updated: ${permission.name} (${permission._id})`);

    return permission;
  } catch (error) {
    logger.error('Update permission error:', error.message);
    throw error;
  }
};

/**
 * Delete permission
 */
const deletePermission = async (permissionId) => {
  try {
    const permission = await Permission.findById(permissionId);
    if (!permission) {
      throw new AppError('Permission not found', 404);
    }

    // Check if permission is assigned to any roles
    const Role = require('../models/Role');
    const rolesWithPermission = await Role.countDocuments({ permissions: permissionId });
    if (rolesWithPermission > 0) {
      throw new AppError('Cannot delete permission that is assigned to roles', 400);
    }

    await Permission.findByIdAndDelete(permissionId);
    logger.info(`Permission deleted: ${permission.name} (${permissionId})`);

    return { message: 'Permission deleted successfully' };
  } catch (error) {
    logger.error('Delete permission error:', error.message);
    throw error;
  }
};

module.exports = {
  getPermissions,
  getPermissionById,
  createPermission,
  updatePermission,
  deletePermission,
};
