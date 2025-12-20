#include "FileOperations.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>
#include <iostream>

namespace FileOps {

std::vector<std::string> readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::vector<std::string> lines;
    lines.reserve(150);

    std::string line;
    
    while (std::getline(file, line)) {
        lines.push_back(line);
        
    }
    
    file.close();
    return lines;
}

bool writeFile(const std::string& filename, 
               const std::vector<std::string>& lines, 
               bool append) {
    std::ofstream file;
    
    if (append) {
        file.open(filename, std::ios::app);
    } else {
        file.open(filename);
    }
    
    if (!file.is_open()) {
        return false;
    }
    
    for (const auto& line : lines) {
        file << line << '\n';
    }
    
    file.close();
    return true;
}

bool modifyLine(const std::string& filename, 
                size_t lineNumber, 
                const std::string& newContent) {
    if (lineNumber < 1) return false;
    
    try {
        auto lines = readFile(filename);
        if (lineNumber > lines.size()) return false;
        lines[lineNumber - 1] = newContent;
        return writeFile(filename, lines, false);
    } catch (...) {
        return false;
    }
}

bool deleteLine(const std::string& filename, size_t lineNumber) {
    if (lineNumber < 1) return false;
    
    try {
        auto lines = readFile(filename);
        if (lineNumber > lines.size()) return false;
        lines.erase(lines.begin() + (lineNumber - 1));
        return writeFile(filename, lines, false);
    } catch (...) {
        return false;
    }
}

std::string getFileInfo(const std::string& filename) {
    std::filesystem::path filePath(filename);
    
    if (!std::filesystem::exists(filePath)) {
        return "File does not exist: " + filename;
    }
    
    std::stringstream info;
    info << "File: " << filename << "\n";
    info << "Size: " << std::filesystem::file_size(filePath) << " bytes\n";
    return info.str();
}

}
