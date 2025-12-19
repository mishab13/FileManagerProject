cmake_minimum_required(VERSION 3.10)
project(FileManagerProject VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(APPLE)
    set(CMAKE_MACOSX_RPATH 1)
endif()

# Статическая библиотека
add_library(FileOperationsStatic STATIC
    static_lib/src/FileOperations.cpp
)

target_include_directories(FileOperationsStatic
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/static_lib/include
)

# Динамическая библиотека
add_library(FileManagerDynamic SHARED
    dynamic_lib/src/FileManager.cpp
)

target_include_directories(FileManagerDynamic
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/dynamic_lib/include
        ${CMAKE_CURRENT_SOURCE_DIR}/static_lib/include
)

target_link_libraries(FileManagerDynamic
    PRIVATE
        FileOperationsStatic
)

# Пример
add_executable(example_program
    example/main.cpp
)

target_link_libraries(example_program
    PRIVATE
        FileManagerDynamic
)
