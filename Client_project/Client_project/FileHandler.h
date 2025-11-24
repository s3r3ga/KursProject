#pragma once
#include <vector>
#include <string>
#include <cstdint>

class FileHandler {
public:
    std::vector<std::vector<uint64_t>> readTextFile(const std::string& filename);
    void writeBinaryFile(const std::string& filename, const std::vector<uint64_t>& data);
};