#include <iostream>
#include "FileManager.h"
#include <thread>

int main() {
    using namespace FileOps;
    
    std::cout << "=== FileManager Example ===\n\n";
    
    // Создаем менеджер файлов
    FileManager manager;
    
    // Открываем файл
    if (manager.open("example.txt")) {
        std::cout << "1. File opened: " << manager.getFilename() << "\n";
        
        // Записываем данные
        std::vector<std::string> data = {
            "Hello, World!",
            "This is C++ FileManager",
            "Example program"
        };
        
        if (manager.write(data)) {
            std::cout << "2. Data written successfully\n";
        }
        
        // Читаем данные
        auto content = manager.read();
        std::cout << "3. File content:\n";
        for (size_t i = 0; i < content.size(); ++i) {
            std::cout << "   " << (i + 1) << ": " << content[i] << "\n";
        }
        
        // Модифицируем строку
        manager.modify(2, "This is MODIFIED line");
        
        // Добавляем строку
        manager.appendLine("This line was appended");
        
        // Читаем после изменений
        content = manager.read();
        std::cout << "\n4. After modifications:\n";
        for (size_t i = 0; i < content.size(); ++i) {
            std::cout << "   " << (i + 1) << ": " << content[i] << "\n";
        }
        
        // Информация о файле
        std::cout << "\n5. File info:\n" << manager.getInfo() << "\n";
        
        // Копируем файл
        if (manager.copyTo("example_copy.txt")) {
            std::cout << "6. File copied to 'example_copy.txt'\n";
        }
        
        // Закрываем файл
        manager.close();
        std::cout << "7. File closed\n";
    }
    
    std::cout << "\n=== Example completed ===\n";
    return 0;
}
