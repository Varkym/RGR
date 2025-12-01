#include "file_processor.h"
#include <fstream>
#include <stdexcept>

std::vector<uint8_t> FileProcessor::readFile(const std::string& filePath) {
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Не удалось открыть файл: " + filePath);
    }
    
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::vector<uint8_t> buffer(size);
    if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        throw std::runtime_error("Ошибка чтения файла: " + filePath);
    }
    
    return buffer;
}

void FileProcessor::writeFile(const std::string& filePath, const std::vector<uint8_t>& data) {
    std::ofstream file(filePath, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Не удалось создать файл: " + filePath);
    }
    
    if (!file.write(reinterpret_cast<const char*>(data.data()), data.size())) {
        throw std::runtime_error("Ошибка записи файла: " + filePath);
    }
}
