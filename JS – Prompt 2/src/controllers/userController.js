const userService = require('../services/userService');
const { asyncHandler } = require('../middleware/errorHandler');

/**
 * Get all users
 */
const getUsers = asyncHandler(async (req, res) => {
  const { page, limit, search, isActive, roleId, sortBy, sortOrder } = req.query;
  
  const result = await userService.getUsers({
    page,
    limit,
    search,
    isActive,
    roleId,
    sortBy,
    sortOrder,
  });

  res.json({
    success: true,
    data: result,
  });
});

/**
 * Get user by ID
 */
const getUserById = asyncHandler(async (req, res) => {
  const user = await userService.getUserById(req.params.id);

  res.json({
    success: true,
    data: {
      user,
    },
  });
});

/**
 * Update user
 */
const updateUser = asyncHandler(async (req, res) => {
  const user = await userService.updateUser(req.params.id, req.body, req.user);

  res.json({
    success: true,
    message: 'User updated successfully',
    data: {
      user,
    },
  });
});

/**
 * Assign roles to user
 */
const assignRoles = asyncHandler(async (req, res) => {
  const { roleIds } = req.body;
  const user = await userService.assignRoles(req.params.id, roleIds, req.user);

  res.json({
    success: true,
    message: 'Roles assigned successfully',
    data: {
      user,
    },
  });
});

/**
 * Deactivate user
 */
const deactivateUser = asyncHandler(async (req, res) => {
  const user = await userService.deactivateUser(req.params.id, req.user);

  res.json({
    success: true,
    message: 'User deactivated successfully',
    data: {
      user,
    },
  });
});

module.exports = {
  getUsers,
  getUserById,
  updateUser,
  assignRoles,
  deactivateUser,
};
