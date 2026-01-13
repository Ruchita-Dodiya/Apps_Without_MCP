#ifndef RESOURCE_MANAGER_H
#define RESOURCE_MANAGER_H

#include "resource.h"
#include "file_resource.h"
#include "memory_resource.h"
#include <string>
#include <unordered_map>
#include <memory>
#include <mutex>

namespace ResourceManager {

/**
 * Central resource manager
 * Manages lifecycle of all resources
 */
class ResourceManager {
public:
    /**
     * Get singleton instance
     */
    static ResourceManager& getInstance();
    
    /**
     * Register a resource
     */
    void registerResource(const std::string& id, ResourcePtr resource);
    
    /**
     * Get a resource by ID (returns raw pointer, resource still owned by manager)
     */
    Resource* getResource(const std::string& id);
    
    /**
     * Remove a resource
     */
    bool removeResource(const std::string& id);
    
    /**
     * Check if resource exists
     */
    bool hasResource(const std::string& id) const;
    
    /**
     * Get number of managed resources
     */
    size_t getResourceCount() const;
    
    /**
     * Clear all resources
     */
    void clear();
    
    /**
     * Create and register a file resource
     */
    std::string createFileResource(const std::string& filename, 
                                   std::ios::openmode mode = std::ios::in);
    
    /**
     * Create and register a memory resource
     */
    std::string createMemoryResource(size_t size);
    
    /**
     * Get statistics about managed resources
     */
    struct Statistics {
        size_t total_resources;
        size_t file_resources;
        size_t memory_resources;
        size_t total_memory_bytes;
    };
    
    Statistics getStatistics() const;
    
private:
    ResourceManager() = default;
    ~ResourceManager() = default;
    
    // Non-copyable, non-movable
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
    ResourceManager(ResourceManager&&) = delete;
    ResourceManager& operator=(ResourceManager&&) = delete;
    
    std::unordered_map<std::string, ResourcePtr> resources_;
    mutable std::mutex mutex_;
    size_t resource_counter_ = 0;
};

} // namespace ResourceManager

#endif /* RESOURCE_MANAGER_H */
