#include "../include/resource_manager.h"
#include "../include/exceptions.h"
#include <sstream>
#include <algorithm>

namespace ResourceManager {

ResourceManager& ResourceManager::getInstance() {
    static ResourceManager instance;
    return instance;
}

void ResourceManager::registerResource(const std::string& id, ResourcePtr resource) {
    if (resource == nullptr) {
        throw InvalidOperationException("Cannot register null resource");
    }
    
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (resources_.find(id) != resources_.end()) {
        throw InvalidOperationException("Resource with ID already exists: " + id);
    }
    
    resources_[id] = std::move(resource);
}

Resource* ResourceManager::getResource(const std::string& id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = resources_.find(id);
    if (it == resources_.end()) {
        return nullptr;
    }
    
    return it->second.get();
}

bool ResourceManager::removeResource(const std::string& id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = resources_.find(id);
    if (it != resources_.end()) {
        resources_.erase(it);
        return true;
    }
    
    return false;
}

bool ResourceManager::hasResource(const std::string& id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return resources_.find(id) != resources_.end();
}

size_t ResourceManager::getResourceCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return resources_.size();
}

void ResourceManager::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    resources_.clear();
}

std::string ResourceManager::createFileResource(const std::string& filename, 
                                                std::ios::openmode mode) {
    std::unique_ptr<FileResource> file;
    
    if (mode & std::ios::in && !(mode & std::ios::out)) {
        file = FileResource::openForReading(filename);
    } else if (mode & std::ios::app) {
        file = FileResource::openForAppending(filename);
    } else {
        file = FileResource::openForWriting(filename);
    }
    
    std::stringstream ss;
    ss << "file_" << resource_counter_++;
    std::string id = ss.str();
    
    registerResource(id, std::move(file));
    return id;
}

std::string ResourceManager::createMemoryResource(size_t size) {
    auto memory = MemoryResource::allocate(size);
    
    std::stringstream ss;
    ss << "memory_" << resource_counter_++;
    std::string id = ss.str();
    
    registerResource(id, std::move(memory));
    return id;
}

ResourceManager::Statistics ResourceManager::getStatistics() const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    Statistics stats = {};
    stats.total_resources = resources_.size();
    
    for (const auto& pair : resources_) {
        ResourceType type = pair.second->getType();
        
        if (type == ResourceType::FILE) {
            stats.file_resources++;
        } else if (type == ResourceType::MEMORY) {
            stats.memory_resources++;
            stats.total_memory_bytes += pair.second->getSize();
        }
    }
    
    return stats;
}

} // namespace ResourceManager
