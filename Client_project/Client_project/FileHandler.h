#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <utility>
using namespace std;

class FileHandler {
public:
    // Чтение векторов из текстового файла
    static vector<vector<uint64_t>> readTextFile(const string& filename);
    
    // Запись результатов в двоичный файл
    static void writeBinaryFile(const string& filename, const vector<uint64_t>& data);
    
    // Чтение учетных данных из файла
    static pair<string, string> readCredentials(const string& filename);
};