#include <iostream>
#include <exception>
#include <string>
#include "UserInterface.h"
#include "ConnectionManager.h"
#include "Authenticator.h"
#include "FileHandler.h"

int main(int argc, char** argv) {
    try {
        std::cout << "=== Клиент для векторных вычислений ===" << std::endl;
        
        // Разбор параметров командной строки
        UserInterface ui;
        if (!ui.parseCommandLine(argc, argv)) {
            std::cout << ui.getHelp();
            return 0;
        }
        auto params = ui.getParams();
        // Вывод информации о параметрах
        std::cout << "Сервер: " << params.serverAddress << ":" << params.serverPort << std::endl;
        std::cout << "Входной файл: " << params.inputFile << std::endl;
        std::cout << "Выходной файл: " << params.outputFile << std::endl;
        std::cout << "Имя пользователя: " << params.username << std::endl;
        
        // Создание объектов классов
        FileHandler fileHandler;
        ConnectionManager connectionManager;
        Authenticator authenticator;
        // Чтение входных данных
        std::cout << "\n--- Чтение входных данных ---" << std::endl;
        auto vectors = fileHandler.readTextFile(params.inputFile);
        // Установка соединения с сервером
        std::cout << "\n--- Установка соединения ---" << std::endl;
        if (!connectionManager.connect(params.serverAddress, params.serverPort)) {
            throw std::runtime_error("Не удалось установить соединение");
        }
        // Аутентификация
        std::cout << "\n--- Аутентификация ---" << std::endl;
        // Фаза 1: Отправка логина
        connectionManager.sendString(params.username);
        std::cout << "Логин отправлен: " << params.username << std::endl;
        // Фаза 2: Получение соли от сервера
        std::string salt = connectionManager.receiveString();
        if (salt == "ERR") {
            throw std::runtime_error("Ошибка аутентификации: пользователь не найден");
        }
        std::cout << "Соль получена от сервера" << std::endl;
        // Фаза 3: Отправка хеша
        std::string hash = authenticator.processSaltAndCreateHash(salt, params.password);
        connectionManager.sendString(hash);
        std::cout << "Хеш отправлен на сервер" << std::endl;
        // Фаза 4: Получение результата аутентификации
        std::string authResult = connectionManager.receiveString();
        if (!authenticator.processAuthResult(authResult)) {
            throw std::runtime_error("Ошибка аутентификации: неверные учетные данные");
        }
        // Работа с векторами
        std::cout << "\n--- Обработка векторов ---" << std::endl;
        // Отправка количества векторов
        connectionManager.sendUint32(static_cast<uint32_t>(vectors.size()));
        std::cout << "Отправлено количество векторов: " << vectors.size() << std::endl;
        std::vector<uint64_t> results;
        int vectorIndex = 0;
        for (const auto& vector : vectors) {
            vectorIndex++;
            // Отправка вектора
            connectionManager.sendVector(vector);
            // Получение результата вычислений
            auto result = connectionManager.receiveVector();
            results.insert(results.end(), result.begin(), result.end());
            std::cout << "Обработан вектор " << vectorIndex << "/" << vectors.size() 
                      << " (размер: " << vector.size() << ")" << std::endl;
        }
        // Сохранение результатов
        std::cout << "\n--- Сохранение результатов ---" << std::endl;
        fileHandler.writeBinaryFile(params.outputFile, results);
        // Закрытие соединения
        connectionManager.disconnect();
        std::cout << "\n=== Вычисления успешно завершены! ===" << std::endl;
        std::cout << "Всего результатов: " << results.size() << " значений" << std::endl;
        std::cout << "Выходной файл: " << params.outputFile << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "\n*** ОШИБКА: " << e.what() << " ***" << std::endl;
        return 1;
    }
    return 0;
}