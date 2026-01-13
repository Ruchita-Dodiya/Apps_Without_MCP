const mongoose = require('mongoose');

const fileSchema = new mongoose.Schema({
  originalName: {
    type: String,
    required: [true, 'Original filename is required'],
    trim: true,
  },
  storedName: {
    type: String,
    required: [true, 'Stored filename is required'],
    unique: true,
    index: true,
  },
  filePath: {
    type: String,
    required: [true, 'File path is required'],
  },
  mimeType: {
    type: String,
    required: [true, 'MIME type is required'],
  },
  detectedMimeType: {
    type: String,
  },
  size: {
    type: Number,
    required: [true, 'File size is required'],
    min: [0, 'File size cannot be negative'],
  },
  extension: {
    type: String,
    required: [true, 'File extension is required'],
  },
  hash: {
    type: String,
    index: true,
  },
  uploadedBy: {
    type: String,
    default: 'anonymous',
  },
  ipAddress: {
    type: String,
  },
  isActive: {
    type: Boolean,
    default: true,
    index: true,
  },
}, {
  timestamps: true,
});

// Index for better query performance
fileSchema.index({ uploadedBy: 1, createdAt: -1 });
fileSchema.index({ mimeType: 1 });
fileSchema.index({ extension: 1 });

// Virtual for file URL (if serving files through API)
fileSchema.virtual('url').get(function () {
  return `/api/files/${this._id}/download`;
});

// Remove file from disk when document is deleted
fileSchema.pre('remove', async function (next) {
  try {
    const fs = require('fs').promises;
    await fs.unlink(this.filePath).catch(() => {
      // Ignore errors if file doesn't exist
    });
    next();
  } catch (error) {
    next(error);
  }
});

module.exports = mongoose.model('File', fileSchema);
