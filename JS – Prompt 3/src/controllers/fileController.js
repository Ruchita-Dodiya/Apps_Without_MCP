const fileService = require('../services/fileService');
const { asyncHandler } = require('../middleware/errorHandler');
const logger = require('../utils/logger');
const fs = require('fs');

/**
 * Upload files
 */
const uploadFiles = asyncHandler(async (req, res) => {
  const files = req.files;
  const validations = req.fileValidations;

  if (!files || files.length === 0) {
    return res.status(400).json({
      success: false,
      message: 'No files uploaded',
    });
  }

  const uploadedFiles = [];
  const errors = [];

  // Process each file
  for (let i = 0; i < files.length; i++) {
    try {
      const file = files[i];
      const validation = validations[i];

      const metadata = {
        uploadedBy: req.body.uploadedBy || req.ip || 'anonymous',
        ipAddress: req.ip,
      };

      const fileRecord = await fileService.saveUploadedFile(file, validation, metadata);
      uploadedFiles.push(fileRecord);
    } catch (error) {
      logger.error(`Error uploading file ${files[i].originalname}:`, error.message);
      errors.push({
        filename: files[i].originalname,
        error: error.message,
      });
    }
  }

  if (uploadedFiles.length === 0) {
    return res.status(500).json({
      success: false,
      message: 'Failed to upload files',
      errors,
    });
  }

  res.status(201).json({
    success: true,
    message: `${uploadedFiles.length} file(s) uploaded successfully`,
    data: {
      files: uploadedFiles,
      ...(errors.length > 0 && { errors }),
    },
  });
});

/**
 * Get all files
 */
const getFiles = asyncHandler(async (req, res) => {
  const { page, limit, uploadedBy, mimeType, extension, search, sortBy, sortOrder } = req.query;

  const result = await fileService.getFiles({
    page,
    limit,
    uploadedBy,
    mimeType,
    extension,
    search,
    sortBy,
    sortOrder,
  });

  res.json({
    success: true,
    data: result,
  });
});

/**
 * Get file by ID
 */
const getFileById = asyncHandler(async (req, res) => {
  const file = await fileService.getFileById(req.params.id);

  res.json({
    success: true,
    data: {
      file,
    },
  });
});

/**
 * Download file
 */
const downloadFile = asyncHandler(async (req, res) => {
  const file = await fileService.getFileById(req.params.id);

  // Check if file exists on disk
  if (!fs.existsSync(file.filePath)) {
    return res.status(404).json({
      success: false,
      message: 'File not found on disk',
    });
  }

  // Set headers for file download
  res.setHeader('Content-Type', file.mimeType);
  res.setHeader('Content-Disposition', `attachment; filename="${file.originalName}"`);
  res.setHeader('Content-Length', file.size);

  // Stream file to response
  const fileStream = fs.createReadStream(file.filePath);
  fileStream.pipe(res);

  logger.info(`File downloaded: ${file.originalName} (${file._id}) by ${req.ip}`);
});

/**
 * Delete file
 */
const deleteFile = asyncHandler(async (req, res) => {
  const result = await fileService.deleteFile(req.params.id);

  res.json({
    success: true,
    message: result.message,
  });
});

/**
 * Get file statistics
 */
const getFileStats = asyncHandler(async (req, res) => {
  const stats = await fileService.getFileStats(req.params.id);

  res.json({
    success: true,
    data: {
      file: stats,
    },
  });
});

module.exports = {
  uploadFiles,
  getFiles,
  getFileById,
  downloadFile,
  deleteFile,
  getFileStats,
};
