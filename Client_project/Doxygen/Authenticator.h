/**
 * @file Authenticator.h
 * @author Ходжаев С.А.
 * @version 1.0
 * @date 2025
 * @copyright ПГУ
 * @brief Заголовочный файл класса Authenticator
 * @details Класс для обработки аутентификации пользователя с использованием SHA-1 хеширования
 */

#pragma once
#include <string>
using namespace std;

/**
 * @class Authenticator
 * @brief Класс для управления процессом аутентификации
 * 
 * @details Обеспечивает вычисление хеша пароля с солью и проверку
 *          результата аутентификации от сервера
 * 
 * @note Использует алгоритм SHA-1 для хеширования
 * @warning Пароль передается в открытом виде в памяти
 */
class Authenticator {
public:
    /**
     * @brief Обработка соли от сервера и создание хеша пароля
     * 
     * @param salt Соль, полученная от сервера
     * @param password Пароль пользователя
     * @return std::string SHA-1 хеш соли и пароля
     * 
     * @exception std::runtime_error Если соль или пароль пустые
     * 
     * @details Конкатенирует соль и пароль, затем вычисляет SHA-1 хеш
     */
    string processSaltAndCreateHash(const string& salt, const string& password);
    
    /**
     * @brief Проверка финального ответа от сервера об аутентификации
     * 
     * @param response Ответ от сервера
     * @return bool true - аутентификация успешна, false - неуспешна
     * 
     * @exception std::runtime_error Если ответ от сервера пустой
     * 
     * @details Ожидает строку "OK" для успешной аутентификации
     */
    bool processAuthResult(const string& response);
    
private:
    /**
     * @brief Вычисление SHA-1 хеша для произвольных данных
     * 
     * @param data Данные для хеширования
     * @return std::string SHA-1 хеш в шестнадцатеричном формате
     * 
     * @details Использует OpenSSL библиотеку для вычисления хеша
     *          Результат возвращается как строка hex символов
     */
    string computeSHA1Hash(const string& data);
};
