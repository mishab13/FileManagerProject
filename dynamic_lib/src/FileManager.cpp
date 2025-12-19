#include "FileManager.h"
#include <fstream>
#include <filesystem>
#include <stdexcept>

namespace FileOps {

FileManager::FileManager() : isOpen(false) {}

bool FileManager::open(const std::string& filename) {
    std::lock_guard<std::mutex> lock(fileMutex);
    
    if (isOpen) {
        close();
    }
    
    // Проверяем существование файла
    if (!std::filesystem::exists(filename)) {
        // Создаем пустой файл
        std::ofstream newFile(filename);
        if (!newFile) {
            return false;
        }
        newFile.close();
    }
    
    currentFile = filename;
    isOpen = true;
    return true;
}

void FileManager::close() {
    std::lock_guard<std::mutex> lock(fileMutex);
    currentFile.clear();
    isOpen = false;
}

bool FileManager::isOpen() const {
    return isOpen;
}

std::vector<std::string> FileManager::read() const {
    if (!isOpen) {
        throw std::runtime_error("No file is open");
    }
    
    std::lock_guard<std::mutex> lock(fileMutex);
    return FileOps::readFile(currentFile);
}

bool FileManager::write(const std::vector<std::string>& lines, bool append) {
    if (!isOpen) {
        return false;
    }
    
    std::lock_guard<std::mutex> lock(fileMutex);
    return FileOps::writeFile(currentFile, lines, append);
}

bool FileManager::appendLine(const std::string& line) {
    return write({line}, true);
}

bool FileManager::modify(size_t lineNumber, const std::string& newContent) {
    if (!isOpen) {
        return false;
    }
    
    std::lock_guard<std::mutex> lock(fileMutex);
    return FileOps::modifyLine(currentFile, lineNumber, newContent);
}

bool FileManager::remove(size_t lineNumber) {
    if (!isOpen) {
        return false;
    }
    
    std::lock_guard<std::mutex> lock(fileMutex);
    return FileOps::deleteLine(currentFile, lineNumber);
}

std::string FileManager::getInfo() const {
    if (!isOpen) {
        return "No file is open";
    }
    
    std::lock_guard<std::mutex> lock(fileMutex);
    return FileOps::getFileInfo(currentFile);
}

bool FileManager::copyTo(const std::string& destination) const {
    if (!isOpen) {
        return false;
    }
    
    std::lock_guard<std::mutex> lock(fileMutex);
    
    try {
        auto lines = FileOps::readFile(currentFile);
        return FileOps::writeFile(destination, lines, false);
    } catch (...) {
        return false;
    }
}

std::string FileManager::getFilename() const {
    return currentFile;
}

FileManager::~FileManager() {
    close();
}

}
