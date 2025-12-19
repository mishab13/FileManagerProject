#ifndef FILEOPERATIONS_H
#define FILEOPERATIONS_H

#include <string>
#include <vector>

namespace FileOps {
    std::vector<std::string> readFile(const std::string& filename);
    bool writeFile(const std::string& filename, 
                   const std::vector<std::string>& lines, 
                   bool append = false);
    bool modifyLine(const std::string& filename, 
                    size_t lineNumber, 
                    const std::string& newContent);
    bool deleteLine(const std::string& filename, size_t lineNumber);
    std::string getFileInfo(const std::string& filename);
}

#endif
