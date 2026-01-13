#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>
#include <memory>
#include <cstddef>

namespace ResourceManager {

/**
 * Resource types
 */
enum class ResourceType {
    FILE,
    MEMORY,
    UNKNOWN
};

/**
 * Base abstract class for all resources
 * Implements RAII pattern
 */
class Resource {
public:
    explicit Resource(const std::string& identifier);
    virtual ~Resource() = default;
    
    // Non-copyable, movable
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
    Resource(Resource&&) noexcept = default;
    Resource& operator=(Resource&&) noexcept = default;
    
    /**
     * Get resource identifier
     */
    const std::string& getIdentifier() const { return identifier_; }
    
    /**
     * Get resource type
     */
    virtual ResourceType getType() const = 0;
    
    /**
     * Check if resource is valid/acquired
     */
    virtual bool isValid() const = 0;
    
    /**
     * Release the resource (RAII cleanup)
     */
    virtual void release() = 0;
    
    /**
     * Get resource size in bytes
     */
    virtual size_t getSize() const = 0;
    
protected:
    std::string identifier_;
    bool acquired_;
};

/**
 * Smart pointer type alias for resources
 */
using ResourcePtr = std::unique_ptr<Resource>;

} // namespace ResourceManager

#endif /* RESOURCE_H */
