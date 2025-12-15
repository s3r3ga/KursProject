/**
 * @file Authenticator.cpp
 * @author Ходжаев С.А.
 * @version 1.0
 * @date 2025
 * @copyright ПГУ
 * @brief Реализация класса Authenticator
 * @details Содержит методы для работы с аутентификацией пользователя
 */

#include "Authenticator.h"
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <iostream>

/**
 * @brief Вычисляет SHA-1 хеш для произвольных данных
 * 
 * @param data Строка данных для хеширования
 * @return std::string SHA-1 хеш в шестнадцатеричном представлении
 * 
 * @details Алгоритм:
 *          1. Создает буфер для хранения хеша
 *          2. Вычисляет SHA-1 с использованием OpenSSL
 *          3. Конвертирует бинарный хеш в шестнадцатеричную строку
 * 
 * @note Длина выходной строки всегда 40 символов (20 байт * 2)
 */
std::string Authenticator::computeSHA1Hash(const std::string& data) {
    unsigned char hash[SHA_DIGEST_LENGTH];
    
    // Вычисление SHA-1 хеша
    SHA1(reinterpret_cast<const unsigned char*>(data.c_str()), data.size(), hash);
    
    // Конвертация в шестнадцатеричную строку
    std::stringstream ss;
    for (int i = 0; i < SHA_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash[i]);
    }
    
    std::cout << "Вычислен SHA-1 хеш для данных длиной " << data.length() << " байт" << std::endl;
    
    return ss.str();
}

/**
 * @brief Обрабатывает соль от сервера и создает хеш пароля
 * 
 * @param salt Соль, полученная от сервера
 * @param password Пароль пользователя
 * @return std::string Хеш соли и пароля
 * 
 * @exception std::runtime_error Если соль пустая
 * @exception std::runtime_error Если пароль пустой
 * 
 * @details Этапы:
 *          1. Проверка входных параметров
 *          2. Конкатенация соли и пароля
 *          3. Вычисление SHA-1 хеша
 * 
 * @warning Не очищает пароль из памяти после использования
 */
std::string Authenticator::processSaltAndCreateHash(const std::string& salt, const std::string& password) {
    if (salt.empty()) {
        throw std::runtime_error("Пустая соль получена от сервера");
    }
    
    if (password.empty()) {
        throw std::runtime_error("Пустой пароль предоставлен");
    }
    
    std::string data = salt + password;
    std::string hash = computeSHA1Hash(data);
    
    std::cout << "Вычислен SHA-1 хеш для соли + пароля" << std::endl;
    return hash;
}

/**
 * @brief Обрабатывает результат аутентификации от сервера
 * 
 * @param response Ответ от сервера
 * @return bool Результат аутентификации
 * 
 * @exception std::runtime_error Если ответ от сервера пустой
 * 
 * @details Проверяет ответ на равенство строке "OK"
 * 
 * @note Ответ "OK" считается успешной аутентификацией
 *       Любой другой ответ считается неудачей
 */
bool Authenticator::processAuthResult(const std::string& response) {
    if (response.empty()) {
        throw std::runtime_error("Пустой ответ аутентификации от сервера");
    }
    
    bool result = (response == "OK");
    std::cout << "Результат аутентификации: " << response << " -> " << (result ? "УСПЕХ" : "НЕУДАЧА") << std::endl;
    return result;
}
