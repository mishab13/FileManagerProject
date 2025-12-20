# Документация File Manager Project

## Описание проекта
Проект содержит две библиотеки для работы с файлами:
1. **Статическая библиотека** (`libfileops.a`) - для статической линковки
2. **Динамическая библиотека** (`libfileops.dylib`) - для динамической загрузки

## 🚀 Быстрый старт

### Сборка проекта
```bash
git clone https://github.com/mishab13/FileManagerProject.git
cd FileManagerProject
mkdir build && cd build
cmake ..
make
Структура после сборки

text
build/
├── static_lib/libfileops.a      # Статическая библиотека
├── dynamic_lib/libfileops.dylib # Динамическая библиотека (macOS)
└── example/filemanager_example  # Пример программы
📖 Использование библиотеки

Подключение в ваш проект

Добавьте в ваш CMakeLists.txt:

cmake
# Подключаем библиотеку
add_subdirectory(FileManagerProject)
target_link_libraries(ваш_проект fileops)

# Подключаем заголовочные файлы
target_include_directories(ваш_проект 
    PRIVATE FileManagerProject/static_lib/include
)
Пример кода

cpp
#include "FileOperations.h"
#include <iostream>

int main() {
    try {
        // Чтение файла
        auto lines = FileOps::readFile("data.txt");
        std::cout << "Прочитано " << lines.size() << " строк" << std::endl;
        
        // Запись в файл
        std::vector<std::string> newData = {"Hello", "World", "From FileManager"};
        if (FileOps::writeFile("output.txt", newData)) {
            std::cout << "Файл записан успешно" << std::endl;
        }
        
        // Информация о файле
        std::cout << FileOps::getFileInfo("output.txt") << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
    
    return 0;
}
📋 API Reference

readFile(const std::string& filename)

Читает файл и возвращает вектор строк.

Параметры: filename - путь к файлу
Возвращает: std::vector<std::string> - строки файла
Исключения: std::runtime_error если файл не может быть открыт
writeFile(const std::string& filename, const std::vector<std::string>& lines, bool append = false)

Записывает строки в файл.

Параметры:

filename - путь к файлу
lines - вектор строк для записи
append - true для добавления в конец, false для перезаписи
Возвращает: bool - true при успешной записи
getFileInfo(const std::string& filename)

Возвращает информацию о файле.

Параметры: filename - путь к файлу
Возвращает: std::string - информация о файле (размер, время изменения)
🧪 Тестирование

bash
cd build
ctest --verbose  # Если есть тесты
📁 Структура исходного кода

text
FileManagerProject/
├── static_lib/           # Статическая библиотека
│   ├── include/          # Заголовочные файлы
│   └── src/              # Исходный код
├── dynamic_lib/          # Динамическая библиотека
├── example/              # Примеры использования
├── docs/                 # Документация
├── CMakeLists.txt        # Основной CMake файл
├── README.md             # Главное описание
└── LICENSE               # Лицензия MIT
🤝 Вклад в проект

Форкните репозиторий
Создайте ветку для новой функции
Сделайте коммит изменений
Отправьте Pull Request
📞 Поддержка

Создайте Issue на GitHub для багов и предложений
Автор: Михаил (mishab13)
