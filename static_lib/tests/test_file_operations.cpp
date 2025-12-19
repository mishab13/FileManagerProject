#include "FileOperations.h"
#include <iostream>
#include <cassert>
#include <filesystem>

void testReadWrite() {
    std::cout << "Testing readFile() and writeFile()...\n";
    
    const std::string testFile = "test_read_write.txt";
    std::vector<std::string> testData = {"Line 1", "Line 2", "Line 3"};
    
    // Test write
    assert(FileOps::writeFile(testFile, testData) == true);
    std::cout << "  ✓ writeFile() passed\n";
    
    // Test read
    auto lines = FileOps::readFile(testFile);
    assert(lines.size() == 3);
    assert(lines[0] == "Line 1");
    assert(lines[1] == "Line 2");
    std::cout << "  ✓ readFile() passed\n";
    
    // Test append
    std::vector<std::string> extraData = {"Line 4"};
    assert(FileOps::writeFile(testFile, extraData, true) == true);
    lines = FileOps::readFile(testFile);
    assert(lines.size() == 4);
    std::cout << "  ✓ append mode passed\n";
    
    std::filesystem::remove(testFile);
    std::cout << "  ✓ All read/write tests passed\n\n";
}

void testModifyLine() {
    std::cout << "Testing modifyLine()...\n";
    
    const std::string testFile = "test_modify.txt";
    std::vector<std::string> testData = {"Original 1", "Original 2", "Original 3"};
    
    FileOps::writeFile(testFile, testData);
    
    // Modify second line
    assert(FileOps::modifyLine(testFile, 2, "Modified line") == true);
    auto lines = FileOps::readFile(testFile);
    assert(lines[1] == "Modified line");
    std::cout << "  ✓ modifyLine() passed\n";
    
    // Test invalid line number
    assert(FileOps::modifyLine(testFile, 0, "Test") == false);
    assert(FileOps::modifyLine(testFile, 100, "Test") == false);
    std::cout << "  ✓ invalid line handling passed\n";
    
    std::filesystem::remove(testFile);
    std::cout << "  ✓ All modify tests passed\n\n";
}

void testDeleteLine() {
    std::cout << "Testing deleteLine()...\n";
    
    const std::string testFile = "test_delete.txt";
    std::vector<std::string> testData = {"Keep 1", "Delete this", "Keep 2"};
    
    FileOps::writeFile(testFile, testData);
    
    // Delete second line
    assert(FileOps::deleteLine(testFile, 2) == true);
    auto lines = FileOps::readFile(testFile);
    assert(lines.size() == 2);
    assert(lines[0] == "Keep 1");
    assert(lines[1] == "Keep 2");
    std::cout << "  ✓ deleteLine() passed\n";
    
    // Test invalid line number
    assert(FileOps::deleteLine(testFile, 0) == false);
    assert(FileOps::deleteLine(testFile, 10) == false);
    std::cout << "  ✓ invalid line handling passed\n";
    
    std::filesystem::remove(testFile);
    std::cout << "  ✓ All delete tests passed\n\n";
}

void testGetFileInfo() {
    std::cout << "Testing getFileInfo()...\n";
    
    const std::string testFile = "test_info.txt";
    std::vector<std::string> testData = {"Test content"};
    
    FileOps::writeFile(testFile, testData);
    
    std::string info = FileOps::getFileInfo(testFile);
    assert(info.find("File: " + testFile) != std::string::npos);
    assert(info.find("Size: ") != std::string::npos);
    std::cout << "  ✓ getFileInfo() for existing file passed\n";
    
    // Test non-existent file
    info = FileOps::getFileInfo("non_existent_file_12345.txt");
    assert(info.find("does not exist") != std::string::npos);
    std::cout << "  ✓ getFileInfo() for non-existent file passed\n";
    
    std::filesystem::remove(testFile);
    std::cout << "  ✓ All file info tests passed\n\n";
}

int main() {
    std::cout << "=== Running FileOperations Library Tests ===\n\n";
    
    try {
        testReadWrite();
        testModifyLine();
        testDeleteLine();
        testGetFileInfo();
        
        std::cout << "=========================================\n";
        std::cout << "✅ All tests passed successfully!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "❌ Test failed: " << e.what() << "\n";
        return 1;
    }
}
