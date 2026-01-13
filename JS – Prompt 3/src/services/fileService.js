const File = require('../models/File');
const {
  generateUniqueFilename,
  calculateFileHash,
  saveFile,
  deleteFile as deleteFileFromDisk,
  getFileStats,
} = require('../utils/fileStorage');
const logger = require('../utils/logger');
const { AppError } = require('../middleware/errorHandler');

/**
 * Save uploaded file
 */
const saveUploadedFile = async (file, validation, metadata = {}) => {
  try {
    // Generate unique filename
    const extension = validation.extension;
    const uniqueFilename = generateUniqueFilename(file.originalname, extension);

    // Save file to disk
    const filePath = await saveFile(file.buffer, uniqueFilename);

    // Calculate file hash
    const hash = await calculateFileHash(file.buffer);

    // Check for duplicate files
    const existingFile = await File.findOne({ hash });
    if (existingFile) {
      logger.info(`Duplicate file detected: ${file.originalname} (hash: ${hash})`);
      // Optionally delete the duplicate file or keep it
      // For now, we'll keep both but mark as duplicate
    }

    // Create file record
    const fileRecord = await File.create({
      originalName: file.originalname,
      storedName: uniqueFilename,
      filePath,
      mimeType: file.mimetype,
      detectedMimeType: validation.detectedMimeType,
      size: file.size,
      extension,
      hash,
      uploadedBy: metadata.uploadedBy || 'anonymous',
      ipAddress: metadata.ipAddress,
    });

    logger.info(`File uploaded successfully: ${file.originalname} -> ${uniqueFilename} (${fileRecord._id})`);

    return fileRecord;
  } catch (error) {
    logger.error('Error saving uploaded file:', error.message);
    throw error;
  }
};

/**
 * Get file by ID
 */
const getFileById = async (fileId) => {
  try {
    const file = await File.findById(fileId);

    if (!file) {
      throw new AppError('File not found', 404);
    }

    if (!file.isActive) {
      throw new AppError('File is inactive', 404);
    }

    return file;
  } catch (error) {
    logger.error('Error getting file by ID:', error.message);
    throw error;
  }
};

/**
 * Get all files with pagination
 */
const getFiles = async (options = {}) => {
  try {
    const {
      page = 1,
      limit = 20,
      uploadedBy,
      mimeType,
      extension,
      search,
      sortBy = 'createdAt',
      sortOrder = 'desc',
    } = options;

    // Build query
    const query = { isActive: true };

    if (uploadedBy) {
      query.uploadedBy = uploadedBy;
    }

    if (mimeType) {
      query.mimeType = mimeType;
    }

    if (extension) {
      query.extension = extension.toLowerCase();
    }

    if (search) {
      query.$or = [
        { originalName: { $regex: search, $options: 'i' } },
        { storedName: { $regex: search, $options: 'i' } },
      ];
    }

    // Calculate pagination
    const skip = (page - 1) * limit;

    // Build sort object
    const sort = {};
    sort[sortBy] = sortOrder === 'asc' ? 1 : -1;

    // Execute query
    const files = await File.find(query)
      .sort(sort)
      .skip(skip)
      .limit(parseInt(limit));

    const total = await File.countDocuments(query);

    return {
      files,
      pagination: {
        page: parseInt(page),
        limit: parseInt(limit),
        total,
        pages: Math.ceil(total / limit),
      },
    };
  } catch (error) {
    logger.error('Error getting files:', error.message);
    throw error;
  }
};

/**
 * Delete file
 */
const deleteFile = async (fileId) => {
  try {
    const file = await getFileById(fileId);

    // Delete file from disk
    await deleteFileFromDisk(file.filePath);

    // Delete file record
    await File.findByIdAndDelete(fileId);

    logger.info(`File deleted: ${file.originalName} (${fileId})`);

    return { message: 'File deleted successfully' };
  } catch (error) {
    logger.error('Error deleting file:', error.message);
    throw error;
  }
};

/**
 * Get file statistics
 */
const getFileStats = async (fileId) => {
  try {
    const file = await getFileById(fileId);

    // Get file stats from disk
    const stats = await getFileStats(file.filePath);

    return {
      ...file.toObject(),
      diskStats: stats,
    };
  } catch (error) {
    logger.error('Error getting file stats:', error.message);
    throw error;
  }
};

module.exports = {
  saveUploadedFile,
  getFileById,
  getFiles,
  deleteFile,
  getFileStats,
};
