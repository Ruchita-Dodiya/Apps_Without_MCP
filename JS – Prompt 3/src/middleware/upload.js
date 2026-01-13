const multer = require('multer');
const { validateFile } = require('../utils/fileValidator');
const logger = require('../utils/logger');
const config = require('../config/config');

/**
 * Configure multer storage (memory storage for validation)
 */
const storage = multer.memoryStorage();

/**
 * File filter function
 */
const fileFilter = (req, file, cb) => {
  // Basic validation - detailed validation happens after upload
  const extension = require('path').extname(file.originalname).toLowerCase();
  
  if (!config.allowedExtensions.includes(extension)) {
    logger.warn(`File upload rejected: invalid extension '${extension}' for file '${file.originalname}'`);
    return cb(new Error(`File extension '${extension}' is not allowed`), false);
  }

  if (!config.allowedMimeTypes.includes(file.mimetype)) {
    logger.warn(`File upload rejected: invalid MIME type '${file.mimetype}' for file '${file.originalname}'`);
    return cb(new Error(`MIME type '${file.mimetype}' is not allowed`), false);
  }

  cb(null, true);
};

/**
 * Multer configuration
 */
const upload = multer({
  storage,
  fileFilter,
  limits: {
    fileSize: config.maxFileSize,
    files: config.maxFiles,
  },
});

/**
 * Middleware to validate uploaded files
 */
const validateUploadedFiles = async (req, res, next) => {
  try {
    if (!req.files || req.files.length === 0) {
      return res.status(400).json({
        success: false,
        message: 'No files uploaded',
      });
    }

    const validationResults = [];
    const errors = [];

    // Validate each file
    for (const file of req.files) {
      const validation = await validateFile(file);
      validationResults.push({
        originalName: file.originalname,
        ...validation,
      });

      if (!validation.isValid) {
        errors.push(...validation.errors);
      }

      // Log warnings
      if (validation.warnings && validation.warnings.length > 0) {
        validation.warnings.forEach(warning => {
          logger.warn(`File validation warning for '${file.originalname}': ${warning}`);
        });
      }
    }

    // If any file failed validation, return error
    if (errors.length > 0) {
      return res.status(400).json({
        success: false,
        message: 'File validation failed',
        errors,
        details: validationResults,
      });
    }

    // Attach validation results to request
    req.fileValidations = validationResults;
    next();
  } catch (error) {
    logger.error('File validation error:', error.message);
    res.status(500).json({
      success: false,
      message: 'Error validating files',
      error: error.message,
    });
  }
};

/**
 * Error handler for multer errors
 */
const handleUploadError = (err, req, res, next) => {
  if (err instanceof multer.MulterError) {
    if (err.code === 'LIMIT_FILE_SIZE') {
      return res.status(400).json({
        success: false,
        message: `File size exceeds maximum allowed size of ${config.maxFileSize / (1024 * 1024)}MB`,
      });
    }

    if (err.code === 'LIMIT_FILE_COUNT') {
      return res.status(400).json({
        success: false,
        message: `Maximum ${config.maxFiles} files allowed per request`,
      });
    }

    if (err.code === 'LIMIT_UNEXPECTED_FILE') {
      return res.status(400).json({
        success: false,
        message: 'Unexpected file field',
      });
    }

    logger.error('Multer error:', err.message);
    return res.status(400).json({
      success: false,
      message: 'File upload error',
      error: err.message,
    });
  }

  if (err) {
    logger.error('Upload error:', err.message);
    return res.status(400).json({
      success: false,
      message: err.message || 'File upload error',
    });
  }

  next();
};

module.exports = {
  upload,
  validateUploadedFiles,
  handleUploadError,
};
