#include "../include/memory_resource.h"
#include "../include/exceptions.h"
#include <cstdlib>
#include <cstring>
#include <new>

namespace ResourceManager {

MemoryResource::MemoryResource(size_t size)
    : Resource("memory_" + std::to_string(reinterpret_cast<uintptr_t>(this))),
      data_(nullptr), size_(size) {
    
    if (size == 0) {
        throw InvalidOperationException("Cannot allocate zero bytes");
    }
    
    try {
        data_ = std::malloc(size);
        if (data_ == nullptr) {
            throw MemoryException("Failed to allocate memory", size);
        }
        
        // Zero-initialize memory
        std::memset(data_, 0, size);
        acquired_ = true;
    } catch (const std::bad_alloc& e) {
        throw MemoryException("Memory allocation failed: " + std::string(e.what()), size);
    }
}

MemoryResource::~MemoryResource() {
    release();
}

std::unique_ptr<MemoryResource> MemoryResource::allocate(size_t size) {
    return std::unique_ptr<MemoryResource>(new MemoryResource(size));
}

std::unique_ptr<MemoryResource> MemoryResource::fromData(const void* data, size_t size) {
    if (data == nullptr && size > 0) {
        throw InvalidOperationException("Cannot create memory resource from null data");
    }
    
    auto resource = allocate(size);
    if (data != nullptr && size > 0) {
        std::memcpy(resource->data_, data, size);
    }
    return resource;
}

void MemoryResource::release() {
    if (data_ != nullptr) {
        std::free(data_);
        data_ = nullptr;
        size_ = 0;
        acquired_ = false;
    }
}

void MemoryResource::copyFrom(const void* source, size_t source_size) {
    if (!isValid()) {
        throw InvalidOperationException("Cannot copy to invalid memory resource");
    }
    
    if (source == nullptr) {
        throw InvalidOperationException("Source pointer is null");
    }
    
    size_t copy_size = (source_size < size_) ? source_size : size_;
    std::memcpy(data_, source, copy_size);
}

void MemoryResource::copyTo(void* destination, size_t dest_size) const {
    if (!isValid()) {
        throw InvalidOperationException("Cannot copy from invalid memory resource");
    }
    
    if (destination == nullptr) {
        throw InvalidOperationException("Destination pointer is null");
    }
    
    size_t copy_size = (dest_size < size_) ? dest_size : size_;
    std::memcpy(destination, data_, copy_size);
}

void MemoryResource::zero() {
    if (!isValid()) {
        throw InvalidOperationException("Cannot zero invalid memory resource");
    }
    std::memset(data_, 0, size_);
}

void MemoryResource::resize(size_t new_size) {
    if (new_size == 0) {
        throw InvalidOperationException("Cannot resize to zero bytes");
    }
    
    void* new_data = std::realloc(data_, new_size);
    if (new_data == nullptr) {
        throw MemoryException("Failed to resize memory", new_size);
    }
    
    data_ = new_data;
    
    // Zero out new memory if expanding
    if (new_size > size_) {
        std::memset(static_cast<char*>(data_) + size_, 0, new_size - size_);
    }
    
    size_ = new_size;
}

} // namespace ResourceManager
