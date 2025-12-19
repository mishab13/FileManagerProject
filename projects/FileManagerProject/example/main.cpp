#include <iostream>
#include "FileOperations.h"

int main() {
    using namespace FileOps;
    
    std::cout << "File Operations Test\n";
    
    // Создаем тестовый файл
    std::vector<std::string> lines = {
        "Line 1",
        "Line 2",
        "Line 3"
    };
    
    if (writeFile("test.txt", lines)) {
        std::cout << "File created successfully\n";
    }
    
    // Читаем файл
    try {
        auto content = readFile("test.txt");
        std::cout << "File content:\n";
        for (const auto& line : content) {
            std::cout << "  " << line << "\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
    
    return 0;
}
