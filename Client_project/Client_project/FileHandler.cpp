#include "FileHandler.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

std::vector<std::vector<uint64_t>> FileHandler::readTextFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }

    std::vector<std::vector<uint64_t>> vectors;
    std::string line;
    int line_num = 0;
    
    std::cout << "Чтение векторов из: " << filename << std::endl;

    while (std::getline(file, line)) {
        line_num++;
        std::vector<uint64_t> vector;
        std::istringstream iss(line);
        uint64_t value;
        
        while (iss >> value) {
            vector.push_back(value);
        }
        
        if (!vector.empty()) {
            vectors.push_back(vector);
            std::cout << "  Строка " << line_num << ": прочитано " << vector.size() << " значений" << std::endl;
        } else {
            std::cout << "  Строка " << line_num << ": пустые или неверные данные" << std::endl;
        }
        
        // Проверка на ошибки чтения
        if (iss.fail() && !iss.eof()) {
            throw std::runtime_error("Ошибка чтения данных из строки " + std::to_string(line_num));
        }
    }

    if (vectors.empty()) {
        throw std::runtime_error("Не найдено корректных данных в файле: " + filename);
    }

    std::cout << "Успешно прочитано " << vectors.size() << " векторов" << std::endl;
    return vectors;
}

void FileHandler::writeBinaryFile(const std::string& filename, const std::vector<uint64_t>& data) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось создать файл: " + filename);
    }

    // Количество результатов
    uint32_t num_results = data.size();
    file.write(reinterpret_cast<const char*>(&num_results), sizeof(num_results));
    
    // Результаты
    if (!data.empty()) {
        file.write(reinterpret_cast<const char*>(data.data()), 
                   data.size() * sizeof(uint64_t));
    }

    if (!file.good()) {
        throw std::runtime_error("Ошибка записи в файл: " + filename);
    }

    std::cout << "Успешно записано " << num_results << " результатов в: " << filename << std::endl;
}

std::pair<std::string, std::string> FileHandler::readCredentials(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл конфигурации: " + filename);
    }

    std::string line;
    if (!std::getline(file, line)) {
        throw std::runtime_error("Пустой файл конфигурации: " + filename);
    }

    size_t pos = line.find(':');
    if (pos == std::string::npos) {
        throw std::runtime_error("Неверный формат файла конфигурации, ожидается 'логин:пароль': " + filename);
    }

    std::string login = line.substr(0, pos);
    std::string password = line.substr(pos + 1);
    
    if (login.empty()) {
        throw std::runtime_error("Пустой логин в файле конфигурации: " + filename);
    }
    
    if (password.empty()) {
        throw std::runtime_error("Пустой пароль в файле конфигурации: " + filename);
    }
    
    std::cout << "Прочитаны учетные данные - логин: " << login << std::endl;
    
    return {login, password};
}