#ifndef FILE_RESOURCE_H
#define FILE_RESOURCE_H

#include "resource.h"
#include <fstream>
#include <string>
#include <memory>

namespace ResourceManager {

/**
 * File resource manager using RAII
 * Automatically closes file on destruction
 */
class FileResource : public Resource {
public:
    /**
     * Open file for reading
     */
    static std::unique_ptr<FileResource> openForReading(const std::string& filename);
    
    /**
     * Open file for writing
     */
    static std::unique_ptr<FileResource> openForWriting(const std::string& filename);
    
    /**
     * Open file for appending
     */
    static std::unique_ptr<FileResource> openForAppending(const std::string& filename);
    
    /**
     * Destructor - automatically closes file (RAII)
     */
    ~FileResource() override;
    
    /**
     * Read data from file
     */
    std::string read(size_t bytes = 0);
    
    /**
     * Read entire file
     */
    std::string readAll();
    
    /**
     * Write data to file
     */
    void write(const std::string& data);
    
    /**
     * Write data to file
     */
    void write(const void* data, size_t size);
    
    /**
     * Get file size
     */
    size_t getSize() const override;
    
    /**
     * Check if file is open
     */
    bool isValid() const override;
    
    /**
     * Get resource type
     */
    ResourceType getType() const override { return ResourceType::FILE; }
    
    /**
     * Release the resource (close file)
     */
    void release() override;
    
    /**
     * Get file stream reference (for advanced operations)
     */
    std::fstream& getStream() { return file_; }
    
    /**
     * Check if end of file reached
     */
    bool eof() const;
    
    /**
     * Get current file position
     */
    std::streampos tell();
    
    /**
     * Seek to position
     */
    void seek(std::streampos pos);
    
private:
    /**
     * Private constructor - use static factory methods
     */
    FileResource(const std::string& filename, std::ios::openmode mode);
    
    std::fstream file_;
    std::string filename_;
    std::ios::openmode mode_;
    bool is_open_;
};

} // namespace ResourceManager

#endif /* FILE_RESOURCE_H */
