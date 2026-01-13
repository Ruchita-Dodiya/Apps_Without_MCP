const Role = require('../models/Role');
const Permission = require('../models/Permission');
const logger = require('../utils/logger');
const { AppError } = require('../middleware/errorHandler');

/**
 * Get all roles
 */
const getRoles = async (options = {}) => {
  try {
    const { isActive, search } = options;

    const query = {};

    if (isActive !== undefined) {
      query.isActive = isActive === 'true';
    }

    if (search) {
      query.$or = [
        { name: { $regex: search, $options: 'i' } },
        { description: { $regex: search, $options: 'i' } },
      ];
    }

    const roles = await Role.find(query)
      .populate('permissions', 'name description resource action')
      .sort({ name: 1 });

    return { roles };
  } catch (error) {
    logger.error('Get roles error:', error.message);
    throw error;
  }
};

/**
 * Get role by ID
 */
const getRoleById = async (roleId) => {
  try {
    const role = await Role.findById(roleId)
      .populate('permissions', 'name description resource action');

    if (!role) {
      throw new AppError('Role not found', 404);
    }

    return role;
  } catch (error) {
    logger.error('Get role by ID error:', error.message);
    throw error;
  }
};

/**
 * Create a new role
 */
const createRole = async (roleData) => {
  try {
    // Check if role already exists
    const existingRole = await Role.findOne({ name: roleData.name });
    if (existingRole) {
      throw new AppError('Role already exists', 400);
    }

    // Verify permissions exist if provided
    if (roleData.permissionIds && roleData.permissionIds.length > 0) {
      const permissions = await Permission.find({
        _id: { $in: roleData.permissionIds },
        isActive: true,
      });

      if (permissions.length !== roleData.permissionIds.length) {
        throw new AppError('One or more permissions not found or inactive', 400);
      }
    }

    const role = await Role.create({
      name: roleData.name,
      description: roleData.description,
      permissions: roleData.permissionIds || [],
    });

    await role.populate('permissions', 'name description resource action');
    logger.info(`Role created: ${role.name} (${role._id})`);

    return role;
  } catch (error) {
    logger.error('Create role error:', error.message);
    throw error;
  }
};

/**
 * Update role
 */
const updateRole = async (roleId, updateData) => {
  try {
    const role = await Role.findById(roleId);
    if (!role) {
      throw new AppError('Role not found', 404);
    }

    // If updating name, check for duplicates
    if (updateData.name && updateData.name !== role.name) {
      const existingRole = await Role.findOne({ name: updateData.name });
      if (existingRole) {
        throw new AppError('Role name already exists', 400);
      }
    }

    // If updating permissions, verify they exist
    if (updateData.permissionIds) {
      const permissions = await Permission.find({
        _id: { $in: updateData.permissionIds },
        isActive: true,
      });

      if (permissions.length !== updateData.permissionIds.length) {
        throw new AppError('One or more permissions not found or inactive', 400);
      }
    }

    Object.assign(role, updateData);
    await role.save();

    await role.populate('permissions', 'name description resource action');
    logger.info(`Role updated: ${role.name} (${role._id})`);

    return role;
  } catch (error) {
    logger.error('Update role error:', error.message);
    throw error;
  }
};

/**
 * Delete role
 */
const deleteRole = async (roleId) => {
  try {
    const role = await Role.findById(roleId);
    if (!role) {
      throw new AppError('Role not found', 404);
    }

    // Check if role is assigned to any users
    const User = require('../models/User');
    const usersWithRole = await User.countDocuments({ roles: roleId });
    if (usersWithRole > 0) {
      throw new AppError('Cannot delete role that is assigned to users', 400);
    }

    await Role.findByIdAndDelete(roleId);
    logger.info(`Role deleted: ${role.name} (${roleId})`);

    return { message: 'Role deleted successfully' };
  } catch (error) {
    logger.error('Delete role error:', error.message);
    throw error;
  }
};

module.exports = {
  getRoles,
  getRoleById,
  createRole,
  updateRole,
  deleteRole,
};
