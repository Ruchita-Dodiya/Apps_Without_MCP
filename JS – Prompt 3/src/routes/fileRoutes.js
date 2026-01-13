const express = require('express');
const router = express.Router();
const fileController = require('../controllers/fileController');
const { upload, validateUploadedFiles, handleUploadError } = require('../middleware/upload');
const { validate } = require('../middleware/validation');
const { validateObjectId, validatePagination } = require('../middleware/validators');

/**
 * @route   POST /api/files/upload
 * @desc    Upload one or more files
 * @access  Public
 */
router.post(
  '/upload',
  upload.array('files', 5), // 'files' is the field name, 5 is max files
  handleUploadError,
  validateUploadedFiles,
  fileController.uploadFiles
);

/**
 * @route   GET /api/files
 * @desc    Get all files with pagination and filtering
 * @access  Public
 */
router.get(
  '/',
  validatePagination,
  validate,
  fileController.getFiles
);

/**
 * @route   GET /api/files/:id
 * @desc    Get file metadata by ID
 * @access  Public
 */
router.get(
  '/:id',
  validateObjectId,
  validate,
  fileController.getFileById
);

/**
 * @route   GET /api/files/:id/download
 * @desc    Download file by ID
 * @access  Public
 */
router.get(
  '/:id/download',
  validateObjectId,
  validate,
  fileController.downloadFile
);

/**
 * @route   GET /api/files/:id/stats
 * @desc    Get file statistics
 * @access  Public
 */
router.get(
  '/:id/stats',
  validateObjectId,
  validate,
  fileController.getFileStats
);

/**
 * @route   DELETE /api/files/:id
 * @desc    Delete file
 * @access  Public
 */
router.delete(
  '/:id',
  validateObjectId,
  validate,
  fileController.deleteFile
);

module.exports = router;
