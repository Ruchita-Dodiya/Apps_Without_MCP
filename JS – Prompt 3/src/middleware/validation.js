const { validationResult } = require('express-validator');
const logger = require('../utils/logger');

/**
 * Validation middleware
 * Checks for validation errors and returns formatted response
 */
const validate = (req, res, next) => {
  const errors = validationResult(req);
  
  if (!errors.isEmpty()) {
    const errorMessages = errors.array().map(error => ({
      field: error.path || error.param,
      message: error.msg,
      value: error.value,
      location: error.location,
    }));

    logger.warn('Validation errors:', {
      path: req.path,
      method: req.method,
      errors: errorMessages,
    });
    
    return res.status(400).json({
      success: false,
      message: 'Validation failed',
      errors: errorMessages,
    });
  }

  next();
};

module.exports = {
  validate,
};
