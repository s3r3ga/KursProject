#include <iostream>
#include <exception>
#include <string>
#include "UserInterface.h"
#include "ConnectionManager.h"
#include "Authenticator.h"
#include "FileHandler.h"

int main(int argc, char** argv) {
    try {
        // 1. Разбор параметров командной строки
        UserInterface ui;
        if (!ui.parseCommandLine(argc, argv)) {
            std::cout << ui.getHelp();
            return 0;
        }
        
        auto params = ui.getParams();
        
        // 2. Создание объектов классов
        FileHandler fileHandler;
        ConnectionManager connectionManager;
        Authenticator authenticator;
        
        // 3. Чтение входных данных
        std::cout << "Reading input data from: " << params.inputFile << std::endl;
        auto vectors = fileHandler.readTextFile(params.inputFile);
        std::cout << "Read " << vectors.size() << " vectors" << std::endl;
        
        // 4. Установка соединения с сервером
        std::cout << "Connecting to server: " << params.serverAddress << ":" << params.serverPort << std::endl;
        if (!connectionManager.connect(params.serverAddress, params.serverPort)) {
            throw std::runtime_error("Connection to server failed");
        }
        std::cout << "Connection established" << std::endl;
        
        // 5. Аутентификация (только схема с серверной солью)
        std::cout << "Starting authentication with server-side salt..." << std::endl;
        
        // Фаза 1: Отправка логина
        connectionManager.sendString(params.username);
        std::cout << "Login sent: " << params.username << std::endl;
        
        // Фаза 2: Получение соли от сервера
        std::string salt = connectionManager.receiveString();
        if (salt == "ERR") {
            throw std::runtime_error("Authentication failed: user not found");
        }
        std::cout << "Salt received from server" << std::endl;
        
        // Фаза 3: Отправка хеша
        std::string hash = authenticator.processSaltAndCreateHash(salt, params.password);
        connectionManager.sendString(hash);
        std::cout << "Hash sent to server" << std::endl;
        
        // Фаза 4: Получение результата аутентификации
        std::string authResult = connectionManager.receiveString();
        if (!authenticator.processAuthResult(authResult)) {
            throw std::runtime_error("Authentication failed: invalid credentials");
        }
        std::cout << "Authentication successful" << std::endl;
        
        // 6. Работа с векторами
        std::cout << "Sending vectors for processing..." << std::endl;
        
        // Отправка количества векторов
        connectionManager.sendUint32(static_cast<uint32_t>(vectors.size()));
        std::cout << "Sent vector count: " << vectors.size() << std::endl;
        
        std::vector<uint64_t> results;
        int vectorIndex = 0;
        
        for (const auto& vector : vectors) {
            vectorIndex++;
            
            // Отправка вектора
            connectionManager.sendVector(vector);
            
            // Получение результата вычислений
            auto result = connectionManager.receiveVector();
            results.insert(results.end(), result.begin(), result.end());
            
            std::cout << "Processed vector " << vectorIndex << "/" << vectors.size() 
                      << " (size: " << vector.size() << ")" << std::endl;
        }
        
        // 7. Сохранение результатов
        std::cout << "Saving results to: " << params.outputFile << std::endl;
        fileHandler.writeBinaryFile(params.outputFile, results);
        
        // 8. Закрытие соединения
        connectionManager.disconnect();
        std::cout << "Connection closed" << std::endl;
        
        std::cout << "\nCalculation completed successfully!" << std::endl;
        std::cout << "Total results saved: " << results.size() << " values" << std::endl;
        std::cout << "Output file: " << params.outputFile << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}