#include "../include/file_resource.h"
#include "../include/exceptions.h"
#include <fstream>
#include <sstream>

namespace ResourceManager {

FileResource::FileResource(const std::string& filename, std::ios::openmode mode)
    : Resource(filename), filename_(filename), mode_(mode), is_open_(false) {
    file_.open(filename, mode);
    
    if (!file_.is_open()) {
        throw FileException("Failed to open file: " + filename, filename);
    }
    
    is_open_ = true;
    acquired_ = true;
}

FileResource::~FileResource() {
    release();
}

std::unique_ptr<FileResource> FileResource::openForReading(const std::string& filename) {
    return std::unique_ptr<FileResource>(new FileResource(filename, std::ios::in | std::ios::binary));
}

std::unique_ptr<FileResource> FileResource::openForWriting(const std::string& filename) {
    return std::unique_ptr<FileResource>(new FileResource(filename, std::ios::out | std::ios::binary | std::ios::trunc));
}

std::unique_ptr<FileResource> FileResource::openForAppending(const std::string& filename) {
    return std::unique_ptr<FileResource>(new FileResource(filename, std::ios::out | std::ios::binary | std::ios::app));
}

void FileResource::release() {
    if (is_open_ && file_.is_open()) {
        file_.close();
        is_open_ = false;
        acquired_ = false;
    }
}

bool FileResource::isValid() const {
    return is_open_ && file_.is_open() && file_.good();
}

size_t FileResource::getSize() const {
    if (!is_open_) {
        return 0;
    }
    
    // Save current position
    std::streampos current_pos = file_.tellg();
    
    // Seek to end
    file_.seekg(0, std::ios::end);
    std::streampos end_pos = file_.tellg();
    
    // Restore position
    file_.seekg(current_pos);
    
    return static_cast<size_t>(end_pos);
}

std::string FileResource::read(size_t bytes) {
    if (!isValid()) {
        throw InvalidOperationException("Cannot read from closed or invalid file: " + filename_);
    }
    
    if (bytes == 0) {
        return readAll();
    }
    
    std::string buffer(bytes, '\0');
    file_.read(&buffer[0], static_cast<std::streamsize>(bytes));
    
    size_t bytes_read = static_cast<size_t>(file_.gcount());
    buffer.resize(bytes_read);
    
    return buffer;
}

std::string FileResource::readAll() {
    if (!isValid()) {
        throw InvalidOperationException("Cannot read from closed or invalid file: " + filename_);
    }
    
    // Save current position
    std::streampos current_pos = file_.tellg();
    
    // Seek to beginning
    file_.seekg(0, std::ios::beg);
    
    // Read entire file
    std::stringstream buffer;
    buffer << file_.rdbuf();
    
    // Restore position
    file_.seekg(current_pos);
    
    return buffer.str();
}

void FileResource::write(const std::string& data) {
    write(data.c_str(), data.size());
}

void FileResource::write(const void* data, size_t size) {
    if (!isValid()) {
        throw InvalidOperationException("Cannot write to closed or invalid file: " + filename_);
    }
    
    if (!(mode_ & std::ios::out)) {
        throw InvalidOperationException("File not opened for writing: " + filename_);
    }
    
    file_.write(static_cast<const char*>(data), static_cast<std::streamsize>(size));
    
    if (file_.fail()) {
        throw FileException("Failed to write to file: " + filename_, filename_);
    }
    
    file_.flush();
}

bool FileResource::eof() const {
    if (!is_open_) {
        return true;
    }
    return file_.eof();
}

std::streampos FileResource::tell() {
    if (!isValid()) {
        throw InvalidOperationException("Cannot get position from invalid file: " + filename_);
    }
    return file_.tellg();
}

void FileResource::seek(std::streampos pos) {
    if (!isValid()) {
        throw InvalidOperationException("Cannot seek in invalid file: " + filename_);
    }
    file_.seekg(pos);
}

} // namespace ResourceManager
