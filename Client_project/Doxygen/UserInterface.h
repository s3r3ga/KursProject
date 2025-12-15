/**
 * @file UserInterface.h
 * @author Ходжаев С.А.
 * @version 1.0
 * @date 2025
 * @copyright ПГУ
 * @brief Заголовочный файл класса UserInterface
 * @details Обработка параметров командной строки и пользовательского интерфейса
 */

#pragma once
#include <string>
using namespace std;

/**
 * @struct ConnectionParams
 * @brief Структура для хранения параметров соединения
 * 
 * @details Содержит все необходимые параметры для работы клиента
 */
struct ConnectionParams {
    string inputFile;        ///< Имя входного текстового файла с векторами
    string outputFile;       ///< Имя выходного бинарного файла для результатов
    string serverAddress;    ///< Адрес сервера (IP или доменное имя)
    int serverPort;          ///< Порт сервера (1-65535)
    string username;         ///< Имя пользователя для аутентификации
    string password;         ///< Пароль для аутентификации
    string configFile;       ///< Файл конфигурации с учетными данными
};

/**
 * @class UserInterface
 * @brief Класс для обработки пользовательского интерфейса
 * 
 * @details Управляет разбором командной строки, предоставляет справку
 *          и хранит параметры соединения
 */
class UserInterface {
private:
    ConnectionParams params;      ///< Параметры соединения
    
public:
    /**
     * @brief Конструктор по умолчанию
     * @details Устанавливает значения параметров по умолчанию
     */
    UserInterface();
    
    /**
     * @brief Разбирает аргументы командной строки
     * 
     * @param argc Количество аргументов
     * @param argv Массив аргументов
     * @return bool true - успешный разбор, false - запрошена справка
     * 
     * @exception std::runtime_error При неизвестных параметрах или ошибках значений
     * 
     * @details Поддерживаемые параметры:
     *          -h, --help - справка
     *          -i, --input - входной файл
     *          -o, --output - выходной файл
     *          -a, --address - адрес сервера
     *          -p, --port - порт сервера
     *          -u, --user - имя пользователя
     *          -w, --password - пароль
     *          -c, --config - файл конфигурации
     */
    bool parseCommandLine(int argc, char** argv);
    
    /**
     * @brief Получает параметры соединения
     * 
     * @return ConnectionParams Структура с параметрами
     */
    ConnectionParams getParams() const { return params; }
    
    /**
     * @brief Получает текст справки
     * 
     * @return string Форматированный текст справки
     */
    string getHelp() const;
};
