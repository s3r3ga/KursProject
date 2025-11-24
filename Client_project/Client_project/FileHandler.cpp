#include "FileHandler.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

std::vector<std::vector<uint64_t>> FileHandler::readTextFile(const std::string& filename) {
    std::vector<std::vector<uint64_t>> vectors;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::string line;
    while (std::getline(file, line)) {
        std::vector<uint64_t> vector;
        std::istringstream iss(line);
        uint64_t value;
        
        while (iss >> value) {
            vector.push_back(value);
        }
        
        if (!vector.empty()) {
            vectors.push_back(vector);
        }
    }
    
    return vectors;
}

void FileHandler::writeBinaryFile(const std::string& filename, const std::vector<uint64_t>& data) {
    std::ofstream file(filename, std::ios::binary);
    
    if (!file.is_open()) {
        throw std::runtime_error("Cannot create file: " + filename);
    }
    
    file.write(reinterpret_cast<const char*>(data.data()), 
               data.size() * sizeof(uint64_t));
}