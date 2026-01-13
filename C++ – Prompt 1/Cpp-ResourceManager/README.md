# C++ Resource Manager

A C++ application that manages resources (files and memory objects) using RAII (Resource Acquisition Is Initialization), classes, namespaces, multiple source/header files, and comprehensive error handling.

## Features

- **RAII Pattern**: Automatic resource cleanup when objects go out of scope
- **File Resource Management**: Safe file I/O with automatic closing
- **Memory Resource Management**: Automatic memory deallocation
- **Central Resource Manager**: Singleton pattern for managing all resources
- **Exception Handling**: Custom exception hierarchy for error handling
- **Namespace Organization**: All code organized in `ResourceManager` namespace
- **Thread-Safe**: Resource manager uses mutex for thread safety
- **Modular Design**: Separated into multiple header and source files

## Project Structure

```
Cpp-ResourceManager/
├── include/
│   ├── exceptions.h          # Custom exception classes
│   ├── resource.h           # Base resource abstract class
│   ├── file_resource.h      # File resource manager
│   ├── memory_resource.h    # Memory resource manager
│   └── resource_manager.h   # Central resource manager
├── src/
│   ├── resource.cpp
│   ├── file_resource.cpp
│   ├── memory_resource.cpp
│   ├── resource_manager.cpp
│   └── main.cpp             # Demonstration program
├── Makefile
└── README.md
```

## Building

### Linux/macOS

```bash
make
```

### Windows

```bash
make
```

Or compile manually:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -g -Iinclude src/*.cpp -o resource_manager.exe
```

## Usage

Run the demonstration program:

```bash
./resource_manager
```

## Key Concepts Demonstrated

### 1. RAII (Resource Acquisition Is Initialization)

Resources are automatically cleaned up when they go out of scope:

```cpp
{
    auto file = FileResource::openForWriting("test.txt");
    file->write("Hello, World!");
    // File automatically closes when file goes out of scope
}
```

### 2. Classes and Inheritance

- `Resource`: Base abstract class for all resources
- `FileResource`: Manages file resources
- `MemoryResource`: Manages memory resources
- Both inherit from `Resource` and implement RAII

### 3. Namespaces

All code is organized in the `ResourceManager` namespace:

```cpp
using namespace ResourceManager;

auto file = FileResource::openForReading("data.txt");
auto memory = MemoryResource::allocate(1024);
```

### 4. Error Handling

Custom exception hierarchy:

```cpp
try {
    auto file = FileResource::openForReading("nonexistent.txt");
} catch (const FileException& e) {
    std::cerr << "File error: " << e.what() << std::endl;
} catch (const ResourceException& e) {
    std::cerr << "Resource error: " << e.what() << std::endl;
}
```

### 5. Multiple Source/Header Files

- Each class has its own header and implementation file
- Clear separation of interface and implementation
- Easy to maintain and extend

## API Examples

### File Resources

```cpp
// Open file for reading
auto file = FileResource::openForReading("data.txt");
std::string content = file->readAll();

// Open file for writing
auto file = FileResource::openForWriting("output.txt");
file->write("Hello, World!");

// File automatically closes when object is destroyed (RAII)
```

### Memory Resources

```cpp
// Allocate memory
auto memory = MemoryResource::allocate(1024);
void* data = memory->getData();

// Create from existing data
std::vector<int> vec = {1, 2, 3, 4, 5};
auto memory = MemoryResource::fromData(vec.data(), vec.size() * sizeof(int));

// Memory automatically deallocated when object is destroyed (RAII)
```

### Resource Manager

```cpp
auto& manager = ResourceManager::getInstance();

// Create and register resources
std::string file_id = manager.createFileResource("data.txt", std::ios::in);
std::string mem_id = manager.createMemoryResource(1024);

// Get statistics
auto stats = manager.getStatistics();
std::cout << "Total resources: " << stats.total_resources << std::endl;

// Access resources
Resource* res = manager.getResource(file_id);

// Cleanup
manager.clear();
```

## Exception Types

- `ResourceException`: Base exception for all resource errors
- `FileException`: File-related errors (includes filename)
- `MemoryException`: Memory-related errors (includes size)
- `InvalidOperationException`: Invalid operations on resources

## Thread Safety

The `ResourceManager` singleton is thread-safe using mutex locks for all operations.

## Requirements

- C++17 or later
- GCC or compatible compiler
- Make (optional, for using Makefile)

## Design Patterns Used

1. **RAII**: Automatic resource cleanup
2. **Singleton**: Resource manager instance
3. **Factory**: Static factory methods for resource creation
4. **Abstract Base Class**: Resource interface
5. **Exception Hierarchy**: Custom exception classes

## Example Output

```
========================================
C++ Resource Manager Demonstration
========================================

=== File Resource Demonstration ===

Created file resource: test_output.txt
Wrote 65 bytes to file
File size: 65 bytes
File resource automatically closed (RAII)
Opened file for reading: test_output.txt
Read 65 bytes from file
Content:
Hello, World!
This is a test file.
RAII ensures automatic cleanup.
File resource automatically closed (RAII)

=== Memory Resource Demonstration ===

Allocated memory resource: memory_0x...
Memory size: 1024 bytes
Memory valid: yes
Written to memory: Hello from memory resource!
Memory resource automatically deallocated (RAII)
...
```

## Cleanup

To remove build artifacts:

```bash
make clean
```

## Notes

- All resources are automatically cleaned up when they go out of scope (RAII)
- The resource manager uses a singleton pattern for global resource tracking
- File resources support reading, writing, and appending modes
- Memory resources support allocation, resizing, and data copying
- All operations include proper error handling with exceptions
