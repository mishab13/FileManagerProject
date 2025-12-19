cat > static_lib/src/FileOperations.cpp << 'EOF'
#include "FileOperations.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>
#include <iostream>

namespace FileOps {

/**
 * @brief Чтение всего содержимого файла
 * @param filename Имя файла для чтения
 * @return Вектор строк из файла
 * @throws std::runtime_error если файл не может быть открыт
 */
std::vector<std::string> readFile(const std::string& filename) {
    // УЛУЧШЕНИЕ ОБРАБОТКИ ОШИБОК: Проверяем существование файла ДО открытия
    if (!std::filesystem::exists(filename)) {
        throw std::runtime_error("File not found: " + filename); // <- ОСНОВНОЕ ИЗМЕНЕНИЕ: Другое сообщение
    }
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file (access denied?): " + filename); // <- Уточнённое сообщение
    }
    
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    file.close();
    if (file.bad()) {
        throw std::runtime_error("Error occurred while reading the file: " + filename); // <- Новая проверка
    }
    return lines;
}

/**
 * @brief Запись содержимого в файл
 * @param filename Имя файла для записи
 * @param lines Вектор строк для записи
 * @param append Флаг добавления в конец файла (true) или перезаписи (false)
 * @return true если запись успешна, false в противном случае
 */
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

/**
 * @brief Изменение конкретной строки в файле
 * @param filename Имя файла
 * @param lineNumber Номер строки для изменения (начиная с 1)
 * @param newContent Новое содержимое строки
 * @return true если изменение успешно, false в противном случае
 */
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

/**
 * @brief Удаление конкретной строки из файла
 * @param filename Имя файла
 * @param lineNumber Номер строки для удаления (начиная с 1)
 * @return true если удаление успешно, false в противном случае
 */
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

/**
 * @brief Получение информации о файле
 * @param filename Имя файла
 * @return Строка с информацией о файле
 */
std::string getFileInfo(const std::string& filename) {
    std::filesystem::path filePath(filename);
    
    if (!std::filesystem::exists(filePath)) {
        return "File does not exist: " + filename;
    }
    
    std::stringstream info;
    info << "File: " << filename << "\n";
    info << "Size: " << std::filesystem::file_size(filePath) << " bytes\n";
    info << "Last modified: " 
         << std::filesystem::last_write_time(filePath).time_since_epoch().count() 
         << " nanoseconds since epoch\n";
    
    return info.str();
}

}
