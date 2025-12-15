/**
 * @file FileHandler.h
 * @author Ходжаев С. А.
 * @version 1.0
 * @date 2025
 * @copyright ПГУ
 * @brief Заголовочный файл класса FileHandler
 * @details Обработка чтения и записи файлов для векторных данных и учетных записей
 */

#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <utility>

/**
 * @class FileHandler
 * @brief Класс для работы с файлами данных и конфигурации
 * 
 * @details Обеспечивает:
 *          - Чтение текстовых файлов с векторными данными
 *          - Запись бинарных файлов с результатами вычислений
 *          - Чтение файлов конфигурации с учетными данными
 * 
 * @note Формат текстового файла с векторами: каждое число на отдельной строке
 * @warning Бинарные файлы несовместимы между разными архитектурами
 */
class FileHandler {
public:
    /**
     * @brief Читает текстовый файл с векторами
     * 
     * @param filename Имя файла для чтения
     * @return std::vector<std::vector<uint64_t>> Вектор векторов чисел
     * 
     * @exception std::runtime_error Если не удалось открыть файл
     * @exception std::runtime_error При некорректном формате данных
     * @exception std::runtime_error Если файл не содержит корректных данных
     * 
     * @details Формат файла:
     *          - Каждая строка содержит один вектор
     *          - Числа в строке разделены пробелами
     *          - Пустые строки игнорируются
     *          - Строки только с пробелами считаются пустыми
     * 
     * @code
     * Пример файла:
     * 1 2 3 4 5
     * 10 20 30
     * 100 200 300 400
     * @endcode
     */
    std::vector<std::vector<uint64_t>> readTextFile(const std::string& filename);
    
    /**
     * @brief Записывает вектор чисел в бинарный файл
     * 
     * @param filename Имя файла для записи
     * @param data Вектор чисел для записи
     * 
     * @exception std::runtime_error Если не удалось создать файл
     * @exception std::runtime_error При ошибке записи в файл
     * 
     * @details Формат бинарного файла:
     *          1. uint32_t - количество элементов
     *          2. Массив uint64_t - данные в порядке байт хоста
     * 
     * @note Для переносимости между системами рекомендуется использовать
     *       сетевой порядок байт, но в текущей реализации используется порядок хоста
     */
    void writeBinaryFile(const std::string& filename, const std::vector<uint64_t>& data);
    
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
     * @details Формат файла конфигурации:
     *          - Одна строка в формате: логин:пароль
     *          - Разделитель - двоеточие (:)
     *          - Пробелы учитываются как часть логина или пароля
     * 
     * @code
     * Пример файла конфигурации:
     * myusername:mypassword
     * @endcode
     * 
     * @warning Файл хранит пароль в открытом виде!
     *          Рекомендуется использовать шифрование для защиты учетных данных
     */
    std::pair<std::string, std::string> readCredentials(const std::string& filename);
};
