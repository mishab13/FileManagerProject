#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "FileOperations.h"
#include <string>
#include <vector>
#include <memory>
#include <mutex>

namespace FileOps {

/**
 * @brief Класс для удобной работы с файлами с поддержкой потокобезопасности
 */
class FileManager {
private:
    std::string currentFile;
    mutable std::mutex fileMutex;
    bool isOpen;
    
public:
    /**
     * @brief Конструктор FileManager
     */
    FileManager();
    
    /**
     * @brief Открывает файл для работы
     * @param filename Имя файла
     * @return true если файл успешно открыт
     */
    bool open(const std::string& filename);
    
    /**
     * @brief Закрывает текущий файл
     */
    void close();
    
    /**
     * @brief Проверяет, открыт ли файл
     * @return true если файл открыт
     */
    bool isOpen() const;
    
    /**
     * @brief Чтение всего файла
     * @return Вектор строк из файла
     * @throws std::runtime_error если файл не открыт
     */
    std::vector<std::string> read() const;
    
    /**
     * @brief Запись в файл
     * @param lines Вектор строк для записи
     * @param append Флаг добавления в конец файла
     * @return true если запись успешна
     */
    bool write(const std::vector<std::string>& lines, bool append = false);
    
    /**
     * @brief Добавление одной строки в файл
     * @param line Строка для добавления
     * @return true если добавление успешно
     */
    bool appendLine(const std::string& line);
    
    /**
     * @brief Изменение строки
     * @param lineNumber Номер строки (начиная с 1)
     * @param newContent Новое содержимое
     * @return true если изменение успешно
     */
    bool modify(size_t lineNumber, const std::string& newContent);
    
    /**
     * @brief Удаление строки
     * @param lineNumber Номер строки (начиная с 1)
     * @return true если удаление успешно
     */
    bool remove(size_t lineNumber);
    
    /**
     * @brief Получение информации о файле
     * @return Строка с информацией
     */
    std::string getInfo() const;
    
    /**
     * @brief Копирование файла
     * @param destination Путь к файлу назначения
     * @return true если копирование успешно
     */
    bool copyTo(const std::string& destination) const;
    
    /**
     * @brief Получение имени текущего файла
     * @return Имя файла
     */
    std::string getFilename() const;
    
    /**
     * @brief Деструктор
     */
    ~FileManager();
};

} // namespace FileOps

#endif // FILEMANAGER_H
