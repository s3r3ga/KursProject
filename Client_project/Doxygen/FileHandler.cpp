/**
 * @file FileHandler.cpp
 * @author Ходжаев С. А.
 * @version 1.0
 * @date 2025
 * @copyright ПГУ
 * @brief Реализация класса FileHandler
 * @details Содержит методы для работы с файлами векторных данных и конфигурации
 */

#include "FileHandler.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

/**
 * @brief Читает текстовый файл с векторными данными
 * 
 * @param filename Имя файла для чтения
 * @return std::vector<std::vector<uint64_t>> Вектор векторов чисел
 * 
 * @exception std::runtime_error Если не удалось открыть файл
 * @exception std::runtime_error При ошибке чтения данных
 * @exception std::runtime_error Если файл не содержит корректных данных
 * 
 * @details Алгоритм чтения:
 *          1. Открытие файла
 *          2. Построчное чтение
 *          3. Парсинг чисел из каждой строки
 *          4. Проверка корректности данных
 *          5. Формирование результата
 * 
 * @note Каждая непустая строка становится отдельным вектором
 * @warning Пустые строки и строки без чисел игнорируются
 * 
 * @see readTextFile в FileHandler.h для формата файла
 */
std::vector<std::vector<uint64_t>> FileHandler::readTextFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }

    std::vector<std::vector<uint64_t>> vectors;
    std::string line;
    int line_num = 0;
    
    std::cout << "Чтение векторов из: " << filename << std::endl;

    // Чтение файла построчно
    while (std::getline(file, line)) {
        line_num++;
        std::vector<uint64_t> vector;
        std::istringstream iss(line);
        uint64_t value;
        
        // Чтение чисел из строки
        while (iss >> value) {
            vector.push_back(value);
        }
        
        // Добавление непустого вектора в результат
        if (!vector.empty()) {
            vectors.push_back(vector);
            std::cout << "  Строка " << line_num << ": прочитано " << vector.size() << " значений" << std::endl;
        } else {
            std::cout << "  Строка " << line_num << ": пустые или неверные данные" << std::endl;
        }
        
        // Проверка на ошибки чтения (кроме конца потока)
        if (iss.fail() && !iss.eof()) {
            throw std::runtime_error("Ошибка чтения данных из строки " + std::to_string(line_num));
        }
    }

    // Проверка, что файл содержит данные
    if (vectors.empty()) {
        throw std::runtime_error("Не найдено корректных данных в файле: " + filename);
    }

    std::cout << "Успешно прочитано " << vectors.size() << " векторов" << std::endl;
    return vectors;
}

/**
 * @brief Записывает вектор чисел в бинарный файл
 * 
 * @param filename Имя файла для записи
 * @param data Вектор чисел для записи
 * 
 * @exception std::runtime_error Если не удалось создать файл
 * @exception std::runtime_error При ошибке записи в файл
 * 
 * @details Структура бинарного файла:
 *          1. Заголовок: uint32_t - количество элементов (4 байта)
 *          2. Данные: массив uint64_t - каждый элемент 8 байт
 * 
 *          Общий размер файла = 4 + (data.size() * 8) байт
 * 
 * @note Файл открывается в бинарном режиме (std::ios::binary)
 * @warning Файлы созданные на системах с разным порядком байт несовместимы
 * 
 * @see writeBinaryFile в FileHandler.h для деталей формата
 */
void FileHandler::writeBinaryFile(const std::string& filename, const std::vector<uint64_t>& data) {
    // Открытие файла в бинарном режиме для записи
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось создать файл: " + filename);
    }

    // Запись количества результатов (4 байта)
    uint32_t num_results = static_cast<uint32_t>(data.size());
    file.write(reinterpret_cast<const char*>(&num_results), sizeof(num_results));
    
    // Запись самих результатов (если они есть)
    if (!data.empty()) {
        file.write(reinterpret_cast<const char*>(data.data()), 
                   data.size() * sizeof(uint64_t));
    }

    // Проверка успешности записи
    if (!file.good()) {
        throw std::runtime_error("Ошибка записи в файл: " + filename);
    }

    std::cout << "Успешно записано " << num_results << " результатов в: " << filename << std::endl;
}

/**
 * @brief Читает файл конфигурации с учетными данными
 * 
 * @param filename Имя файла конфигурации
 * @return std::pair<std::string, std::string> Пара: логин и пароль
 * 
 * @exception std::runtime_error Если не удалось открыть файл
 * @exception std::runtime_error Если файл пустой
 * @exception std::runtime_error При неверном формате файла
 * @exception std::runtime_error Если логин или пароль пустые
 * 
 * @details Алгоритм чтения:
 *          1. Открытие файла
 *          2. Чтение первой строки
 *          3. Поиск разделителя ':'
 *          4. Извлечение логина и пароля
 *          5. Проверка на пустые значения
 * 
 * @note Читается только первая строка файла
 * @warning Пароль хранится в открытом виде! Не используйте в production
 * 
 * @see readCredentials в FileHandler.h для формата файла
 */
std::pair<std::string, std::string> FileHandler::readCredentials(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл конфигурации: " + filename);
    }

    std::string line;
    // Чтение первой строки файла
    if (!std::getline(file, line)) {
        throw std::runtime_error("Пустой файл конфигурации: " + filename);
    }

    // Поиск разделителя логина и пароля
    size_t pos = line.find(':');
    if (pos == std::string::npos) {
        throw std::runtime_error("Неверный формат файла конфигурации, ожидается 'логин:пароль': " + filename);
    }

    // Извлечение логина и пароля
    std::string login = line.substr(0, pos);
    std::string password = line.substr(pos + 1);
    
    // Проверка на пустые значения
    if (login.empty()) {
        throw std::runtime_error("Пустой логин в файле конфигурации: " + filename);
    }
    
    if (password.empty()) {
        throw std::runtime_error("Пустой пароль в файле конфигурации: " + filename);
    }
    
    // Логирование успешного чтения (без пароля в логе)
    std::cout << "Прочитаны учетные данные - логин: " << login << std::endl;
    
    return {login, password};
}
