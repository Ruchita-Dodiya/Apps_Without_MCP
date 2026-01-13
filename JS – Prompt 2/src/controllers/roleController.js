const roleService = require('../services/roleService');
const { asyncHandler } = require('../middleware/errorHandler');

/**
 * Get all roles
 */
const getRoles = asyncHandler(async (req, res) => {
  const { isActive, search } = req.query;
  const result = await roleService.getRoles({ isActive, search });

  res.json({
    success: true,
    data: result,
  });
});

/**
 * Get role by ID
 */
const getRoleById = asyncHandler(async (req, res) => {
  const role = await roleService.getRoleById(req.params.id);

  res.json({
    success: true,
    data: {
      role,
    },
  });
});

/**
 * Create a new role
 */
const createRole = asyncHandler(async (req, res) => {
  const role = await roleService.createRole(req.body);

  res.status(201).json({
    success: true,
    message: 'Role created successfully',
    data: {
      role,
    },
  });
});

/**
 * Update role
 */
const updateRole = asyncHandler(async (req, res) => {
  const role = await roleService.updateRole(req.params.id, req.body);

  res.json({
    success: true,
    message: 'Role updated successfully',
    data: {
      role,
    },
  });
});

/**
 * Delete role
 */
const deleteRole = asyncHandler(async (req, res) => {
  const result = await roleService.deleteRole(req.params.id);

  res.json({
    success: true,
    message: result.message,
  });
});

module.exports = {
  getRoles,
  getRoleById,
  createRole,
  updateRole,
  deleteRole,
};
