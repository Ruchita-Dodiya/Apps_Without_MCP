#include "../include/file_resource.h"
#include "../include/memory_resource.h"
#include "../include/resource_manager.h"
#include "../include/exceptions.h"
#include <iostream>
#include <vector>
#include <string>
#include <cstring>

using namespace ResourceManager;

void demonstrateFileResource() {
    std::cout << "\n=== File Resource Demonstration ===\n" << std::endl;
    
    try {
        // Create a test file
        {
            auto file = FileResource::openForWriting("test_output.txt");
            std::cout << "Created file resource: " << file->getIdentifier() << std::endl;
            
            std::string content = "Hello, World!\nThis is a test file.\nRAII ensures automatic cleanup.";
            file->write(content);
            std::cout << "Wrote " << content.size() << " bytes to file" << std::endl;
            std::cout << "File size: " << file->getSize() << " bytes" << std::endl;
            
            // File automatically closes when file goes out of scope (RAII)
        }
        std::cout << "File resource automatically closed (RAII)" << std::endl;
        
        // Read the file back
        {
            auto file = FileResource::openForReading("test_output.txt");
            std::cout << "Opened file for reading: " << file->getIdentifier() << std::endl;
            
            std::string content = file->readAll();
            std::cout << "Read " << content.size() << " bytes from file" << std::endl;
            std::cout << "Content:\n" << content << std::endl;
            
            // File automatically closes (RAII)
        }
        std::cout << "File resource automatically closed (RAII)" << std::endl;
        
    } catch (const FileException& e) {
        std::cerr << "File error: " << e.what() << std::endl;
        if (!e.getFilename().empty()) {
            std::cerr << "  Filename: " << e.getFilename() << std::endl;
        }
    } catch (const ResourceException& e) {
        std::cerr << "Resource error: " << e.what() << std::endl;
    }
}

void demonstrateMemoryResource() {
    std::cout << "\n=== Memory Resource Demonstration ===\n" << std::endl;
    
    try {
        // Allocate memory
        {
            auto memory = MemoryResource::allocate(1024);
            std::cout << "Allocated memory resource: " << memory->getIdentifier() << std::endl;
            std::cout << "Memory size: " << memory->getSize() << " bytes" << std::endl;
            std::cout << "Memory valid: " << (memory->isValid() ? "yes" : "no") << std::endl;
            
            // Use the memory
            char* data = static_cast<char*>(memory->getData());
            std::string message = "Hello from memory resource!";
            std::memcpy(data, message.c_str(), message.size() + 1);
            
            std::cout << "Written to memory: " << data << std::endl;
            
            // Memory automatically deallocated when memory goes out of scope (RAII)
        }
        std::cout << "Memory resource automatically deallocated (RAII)" << std::endl;
        
        // Create memory from existing data
        {
            std::vector<int> source_data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
            auto memory = MemoryResource::fromData(
                source_data.data(), 
                source_data.size() * sizeof(int)
            );
            
            std::cout << "Created memory resource from data" << std::endl;
            std::cout << "Memory size: " << memory->getSize() << " bytes" << std::endl;
            
            // Verify data
            int* data = static_cast<int*>(memory->getData());
            std::cout << "Data in memory: ";
            for (size_t i = 0; i < source_data.size(); ++i) {
                std::cout << data[i] << " ";
            }
            std::cout << std::endl;
            
            // Resize memory
            memory->resize(2048);
            std::cout << "Resized memory to: " << memory->getSize() << " bytes" << std::endl;
            
            // Memory automatically deallocated (RAII)
        }
        std::cout << "Memory resource automatically deallocated (RAII)" << std::endl;
        
    } catch (const MemoryException& e) {
        std::cerr << "Memory error: " << e.what() << std::endl;
        std::cerr << "  Size: " << e.getSize() << " bytes" << std::endl;
    } catch (const ResourceException& e) {
        std::cerr << "Resource error: " << e.what() << std::endl;
    }
}

void demonstrateResourceManager() {
    std::cout << "\n=== Resource Manager Demonstration ===\n" << std::endl;
    
    try {
        auto& manager = ResourceManager::getInstance();
        
        // Create file resources through manager
        std::string file_id1 = manager.createFileResource("managed_file1.txt", std::ios::out);
        std::string file_id2 = manager.createFileResource("managed_file2.txt", std::ios::out);
        
        std::cout << "Created file resources: " << file_id1 << ", " << file_id2 << std::endl;
        
        // Create memory resources through manager
        std::string mem_id1 = manager.createMemoryResource(512);
        std::string mem_id2 = manager.createMemoryResource(1024);
        
        std::cout << "Created memory resources: " << mem_id1 << ", " << mem_id2 << std::endl;
        
        // Get statistics
        auto stats = manager.getStatistics();
        std::cout << "\nResource Manager Statistics:" << std::endl;
        std::cout << "  Total resources: " << stats.total_resources << std::endl;
        std::cout << "  File resources: " << stats.file_resources << std::endl;
        std::cout << "  Memory resources: " << stats.memory_resources << std::endl;
        std::cout << "  Total memory bytes: " << stats.total_memory_bytes << std::endl;
        
        // Access resources
        Resource* file_res = manager.getResource(file_id1);
        if (file_res) {
            std::cout << "\nRetrieved resource: " << file_res->getIdentifier() << std::endl;
            std::cout << "  Type: " << (file_res->getType() == ResourceType::FILE ? "FILE" : "MEMORY") << std::endl;
            std::cout << "  Size: " << file_res->getSize() << " bytes" << std::endl;
        }
        
        // Remove a resource
        if (manager.removeResource(mem_id1)) {
            std::cout << "\nRemoved resource: " << mem_id1 << std::endl;
        }
        
        // Final statistics
        stats = manager.getStatistics();
        std::cout << "\nFinal Statistics:" << std::endl;
        std::cout << "  Total resources: " << stats.total_resources << std::endl;
        
        // Cleanup
        manager.clear();
        std::cout << "\nCleared all resources" << std::endl;
        
    } catch (const ResourceException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

void demonstrateErrorHandling() {
    std::cout << "\n=== Error Handling Demonstration ===\n" << std::endl;
    
    // Try to open non-existent file
    try {
        auto file = FileResource::openForReading("nonexistent_file.txt");
    } catch (const FileException& e) {
        std::cout << "Caught FileException: " << e.what() << std::endl;
        std::cout << "  Filename: " << e.getFilename() << std::endl;
    }
    
    // Try to allocate invalid memory size
    try {
        auto memory = MemoryResource::allocate(0);
    } catch (const InvalidOperationException& e) {
        std::cout << "Caught InvalidOperationException: " << e.what() << std::endl;
    }
    
    // Try invalid operation on closed file
    try {
        auto file = FileResource::openForWriting("temp.txt");
        file->release(); // Close the file
        file->readAll(); // Try to read from closed file
    } catch (const InvalidOperationException& e) {
        std::cout << "Caught InvalidOperationException: " << e.what() << std::endl;
    }
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "C++ Resource Manager Demonstration" << std::endl;
    std::cout << "========================================" << std::endl;
    
    demonstrateFileResource();
    demonstrateMemoryResource();
    demonstrateResourceManager();
    demonstrateErrorHandling();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Demonstration Complete" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
