#ifndef MEMORY_RESOURCE_H
#define MEMORY_RESOURCE_H

#include "resource.h"
#include <cstddef>
#include <memory>
#include <cstring>

namespace ResourceManager {

/**
 * Memory resource manager using RAII
 * Automatically deallocates memory on destruction
 */
class MemoryResource : public Resource {
public:
    /**
     * Allocate memory resource
     */
    static std::unique_ptr<MemoryResource> allocate(size_t size);
    
    /**
     * Create memory resource from existing data (copies data)
     */
    static std::unique_ptr<MemoryResource> fromData(const void* data, size_t size);
    
    /**
     * Destructor - automatically deallocates memory (RAII)
     */
    ~MemoryResource() override;
    
    /**
     * Get pointer to allocated memory
     */
    void* getData() { return data_; }
    
    /**
     * Get const pointer to allocated memory
     */
    const void* getData() const { return data_; }
    
    /**
     * Get memory size
     */
    size_t getSize() const override { return size_; }
    
    /**
     * Check if memory is valid
     */
    bool isValid() const override { return data_ != nullptr && acquired_; }
    
    /**
     * Get resource type
     */
    ResourceType getType() const override { return ResourceType::MEMORY; }
    
    /**
     * Release the resource (deallocate memory)
     */
    void release() override;
    
    /**
     * Copy data into this memory resource
     */
    void copyFrom(const void* source, size_t source_size);
    
    /**
     * Copy data from this memory resource
     */
    void copyTo(void* destination, size_t dest_size) const;
    
    /**
     * Zero out the memory
     */
    void zero();
    
    /**
     * Resize the memory (reallocates)
     */
    void resize(size_t new_size);
    
private:
    /**
     * Private constructor - use static factory methods
     */
    explicit MemoryResource(size_t size);
    
    void* data_;
    size_t size_;
};

} // namespace ResourceManager

#endif /* MEMORY_RESOURCE_H */
