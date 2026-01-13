const permissionService = require('../services/permissionService');
const { asyncHandler } = require('../middleware/errorHandler');

/**
 * Get all permissions
 */
const getPermissions = asyncHandler(async (req, res) => {
  const { resource, action, isActive, search } = req.query;
  const result = await permissionService.getPermissions({ resource, action, isActive, search });

  res.json({
    success: true,
    data: result,
  });
});

/**
 * Get permission by ID
 */
const getPermissionById = asyncHandler(async (req, res) => {
  const permission = await permissionService.getPermissionById(req.params.id);

  res.json({
    success: true,
    data: {
      permission,
    },
  });
});

/**
 * Create a new permission
 */
const createPermission = asyncHandler(async (req, res) => {
  const permission = await permissionService.createPermission(req.body);

  res.status(201).json({
    success: true,
    message: 'Permission created successfully',
    data: {
      permission,
    },
  });
});

/**
 * Update permission
 */
const updatePermission = asyncHandler(async (req, res) => {
  const permission = await permissionService.updatePermission(req.params.id, req.body);

  res.json({
    success: true,
    message: 'Permission updated successfully',
    data: {
      permission,
    },
  });
});

/**
 * Delete permission
 */
const deletePermission = asyncHandler(async (req, res) => {
  const result = await permissionService.deletePermission(req.params.id);

  res.json({
    success: true,
    message: result.message,
  });
});

module.exports = {
  getPermissions,
  getPermissionById,
  createPermission,
  updatePermission,
  deletePermission,
};
