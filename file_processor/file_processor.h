#ifndef FILE_PROCESSOR_H
#define FILE_PROCESSOR_H

#include <vector>
#include <string>

class FileProcessor {
public:
    static std::vector<uint8_t> readFile(const std::string& filePath);
    static void writeFile(const std::string& filePath, const std::vector<uint8_t>& data);
};

#endif
