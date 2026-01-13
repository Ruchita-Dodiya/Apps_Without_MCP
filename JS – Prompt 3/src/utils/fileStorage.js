const fs = require('fs').promises;
const path = require('path');
const crypto = require('crypto');
const config = require('../config/config');
const logger = require('./logger');

/**
 * Generate a unique filename
 * @param {string} originalName - Original filename
 * @param {string} extension - File extension
 * @returns {string} Unique filename
 */
const generateUniqueFilename = (originalName, extension) => {
  if (config.preserveOriginalName) {
    const timestamp = Date.now();
    const randomString = crypto.randomBytes(8).toString('hex');
    const basename = path.basename(originalName, extension);
    return `${basename}_${timestamp}_${randomString}${extension}`;
  }

  const randomString = crypto.randomBytes(16).toString('hex');
  return `${randomString}${extension}`;
};

/**
 * Calculate file hash (SHA-256)
 * @param {Buffer} buffer - File buffer
 * @returns {Promise<string>} File hash
 */
const calculateFileHash = async (buffer) => {
  return crypto.createHash('sha256').update(buffer).digest('hex');
};

/**
 * Save file to disk
 * @param {Buffer} buffer - File buffer
 * @param {string} filename - Filename to save
 * @returns {Promise<string>} Full path to saved file
 */
const saveFile = async (buffer, filename) => {
  try {
    const filePath = path.join(config.uploadDir, filename);
    await fs.writeFile(filePath, buffer);
    logger.debug(`File saved: ${filePath}`);
    return filePath;
  } catch (error) {
    logger.error('Error saving file:', error.message);
    throw new Error(`Failed to save file: ${error.message}`);
  }
};

/**
 * Delete file from disk
 * @param {string} filePath - Path to file
 * @returns {Promise<void>}
 */
const deleteFile = async (filePath) => {
  try {
    await fs.unlink(filePath);
    logger.debug(`File deleted: ${filePath}`);
  } catch (error) {
    if (error.code !== 'ENOENT') {
      logger.error('Error deleting file:', error.message);
      throw new Error(`Failed to delete file: ${error.message}`);
    }
  }
};

/**
 * Check if file exists
 * @param {string} filePath - Path to file
 * @returns {Promise<boolean>}
 */
const fileExists = async (filePath) => {
  try {
    await fs.access(filePath);
    return true;
  } catch {
    return false;
  }
};

/**
 * Get file stats
 * @param {string} filePath - Path to file
 * @returns {Promise<Object>} File stats
 */
const getFileStats = async (filePath) => {
  try {
    const stats = await fs.stat(filePath);
    return {
      size: stats.size,
      created: stats.birthtime,
      modified: stats.mtime,
    };
  } catch (error) {
    logger.error('Error getting file stats:', error.message);
    throw new Error(`Failed to get file stats: ${error.message}`);
  }
};

/**
 * Ensure directory exists
 * @param {string} dirPath - Directory path
 * @returns {Promise<void>}
 */
const ensureDirectoryExists = async (dirPath) => {
  try {
    await fs.mkdir(dirPath, { recursive: true });
  } catch (error) {
    logger.error('Error creating directory:', error.message);
    throw new Error(`Failed to create directory: ${error.message}`);
  }
};

module.exports = {
  generateUniqueFilename,
  calculateFileHash,
  saveFile,
  deleteFile,
  fileExists,
  getFileStats,
  ensureDirectoryExists,
};
