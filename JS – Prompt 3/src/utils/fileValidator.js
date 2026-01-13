const fs = require('fs');
const path = require('path');
const { fileTypeFromBuffer } = require('file-type');
const config = require('../config/config');
const logger = require('./logger');

/**
 * Validate file size
 * @param {number} fileSize - File size in bytes
 * @returns {Object} { isValid: boolean, error?: string }
 */
const validateFileSize = (fileSize) => {
  if (fileSize > config.maxFileSize) {
    return {
      isValid: false,
      error: `File size exceeds maximum allowed size of ${config.maxFileSize / (1024 * 1024)}MB`,
    };
  }

  if (fileSize === 0) {
    return {
      isValid: false,
      error: 'File is empty',
    };
  }

  return { isValid: true };
};

/**
 * Validate file extension
 * @param {string} filename - Original filename
 * @returns {Object} { isValid: boolean, extension?: string, error?: string }
 */
const validateFileExtension = (filename) => {
  const extension = path.extname(filename).toLowerCase();

  if (!extension) {
    return {
      isValid: false,
      error: 'File must have an extension',
    };
  }

  if (!config.allowedExtensions.includes(extension)) {
    return {
      isValid: false,
      extension,
      error: `File extension '${extension}' is not allowed. Allowed extensions: ${config.allowedExtensions.join(', ')}`,
    };
  }

  return { isValid: true, extension };
};

/**
 * Validate MIME type
 * @param {string} mimeType - MIME type
 * @returns {Object} { isValid: boolean, error?: string }
 */
const validateMimeType = (mimeType) => {
  if (!mimeType) {
    return {
      isValid: false,
      error: 'MIME type is required',
    };
  }

  if (!config.allowedMimeTypes.includes(mimeType)) {
    return {
      isValid: false,
      error: `MIME type '${mimeType}' is not allowed. Allowed types: ${config.allowedMimeTypes.join(', ')}`,
    };
  }

  return { isValid: true };
};

/**
 * Detect MIME type from file buffer
 * @param {Buffer} buffer - File buffer
 * @returns {Promise<string|null>} Detected MIME type
 */
const detectMimeType = async (buffer) => {
  try {
    const fileType = await fileTypeFromBuffer(buffer);
    return fileType ? fileType.mime : null;
  } catch (error) {
    logger.warn('Error detecting MIME type:', error.message);
    return null;
  }
};

/**
 * Validate filename (prevent path traversal and dangerous characters)
 * @param {string} filename - Original filename
 * @returns {Object} { isValid: boolean, sanitized?: string, error?: string }
 */
const validateFilename = (filename) => {
  if (!filename || filename.trim().length === 0) {
    return {
      isValid: false,
      error: 'Filename cannot be empty',
    };
  }

  // Remove path components
  const basename = path.basename(filename);
  
  // Remove dangerous characters
  const sanitized = basename.replace(/[^a-zA-Z0-9._-]/g, '_');
  
  // Limit filename length
  const maxLength = 255;
  const finalName = sanitized.length > maxLength
    ? sanitized.substring(0, maxLength - path.extname(sanitized).length) + path.extname(sanitized)
    : sanitized;

  if (finalName.length === 0) {
    return {
      isValid: false,
      error: 'Invalid filename after sanitization',
    };
  }

  return { isValid: true, sanitized: finalName };
};

/**
 * Comprehensive file validation
 * @param {Object} file - File object from multer
 * @returns {Promise<Object>} Validation result
 */
const validateFile = async (file) => {
  const errors = [];
  const warnings = [];

  // Validate file exists
  if (!file) {
    return {
      isValid: false,
      errors: ['No file provided'],
    };
  }

  // Validate file size
  const sizeValidation = validateFileSize(file.size);
  if (!sizeValidation.isValid) {
    errors.push(sizeValidation.error);
  }

  // Validate filename
  const filenameValidation = validateFilename(file.originalname);
  if (!filenameValidation.isValid) {
    errors.push(filenameValidation.error);
  }

  // Validate extension
  const extensionValidation = validateFileExtension(file.originalname);
  if (!extensionValidation.isValid) {
    errors.push(extensionValidation.error);
  }

  // Validate MIME type from request
  const mimeValidation = validateMimeType(file.mimetype);
  if (!mimeValidation.isValid) {
    warnings.push(`MIME type from request: ${mimeValidation.error}`);
  }

  // Detect actual MIME type from file content
  let detectedMimeType = null;
  if (file.buffer) {
    detectedMimeType = await detectMimeType(file.buffer);
    
    if (detectedMimeType) {
      const detectedMimeValidation = validateMimeType(detectedMimeType);
      if (!detectedMimeValidation.isValid) {
        errors.push(`Detected MIME type '${detectedMimeType}' is not allowed`);
      } else if (detectedMimeType !== file.mimetype) {
        warnings.push(`MIME type mismatch: request claims '${file.mimetype}' but detected '${detectedMimeType}'`);
      }
    }
  }

  return {
    isValid: errors.length === 0,
    errors,
    warnings,
    extension: extensionValidation.extension,
    detectedMimeType: detectedMimeType || file.mimetype,
    sanitizedFilename: filenameValidation.sanitized,
  };
};

module.exports = {
  validateFileSize,
  validateFileExtension,
  validateMimeType,
  validateFilename,
  detectMimeType,
  validateFile,
};
