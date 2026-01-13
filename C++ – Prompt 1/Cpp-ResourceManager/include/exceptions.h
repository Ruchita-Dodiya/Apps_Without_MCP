#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

namespace ResourceManager {

/**
 * Base exception class for resource management errors
 */
class ResourceException : public std::exception {
public:
    explicit ResourceException(const std::string& message) 
        : message_(message) {}
    
    virtual ~ResourceException() noexcept = default;
    
    const char* what() const noexcept override {
        return message_.c_str();
    }
    
protected:
    std::string message_;
};

/**
 * Exception for file-related errors
 */
class FileException : public ResourceException {
public:
    explicit FileException(const std::string& message, const std::string& filename = "")
        : ResourceException(message), filename_(filename) {}
    
    const std::string& getFilename() const { return filename_; }
    
private:
    std::string filename_;
};

/**
 * Exception for memory-related errors
 */
class MemoryException : public ResourceException {
public:
    explicit MemoryException(const std::string& message, size_t size = 0)
        : ResourceException(message), size_(size) {}
    
    size_t getSize() const { return size_; }
    
private:
    size_t size_;
};

/**
 * Exception for invalid operations
 */
class InvalidOperationException : public ResourceException {
public:
    explicit InvalidOperationException(const std::string& message)
        : ResourceException(message) {}
};

} // namespace ResourceManager

#endif /* EXCEPTIONS_H */
