#include "UserInterface.h"
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <stdexcept>

UserInterface::UserInterface() {
    // Установка значений по умолчанию
    params.inputFile = "input.txt";
    params.outputFile = "output.bin";
    params.serverAddress = "127.0.0.1";
    params.serverPort = 33333;
    params.username = "user";
    params.password = "P@ssW0rd";
    params.configFile = "config.txt";
}

bool UserInterface::parseCommandLine(int argc, char** argv) {
    // Парсинг аргументов командной строки
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            return false;
        }
        else if ((strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--input") == 0) && i + 1 < argc) {
            params.inputFile = argv[++i];
        }
        else if ((strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) && i + 1 < argc) {
            params.outputFile = argv[++i];
        }
        else if ((strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--address") == 0) && i + 1 < argc) {
            params.serverAddress = argv[++i];
        }
        else if ((strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--port") == 0) && i + 1 < argc) {
            try {
                params.serverPort = std::stoi(argv[++i]);
                if (params.serverPort <= 0 || params.serverPort > 65535) {
                    throw std::out_of_range("Порт вне диапазона");
                }
            } catch (const std::exception& e) {
                throw std::runtime_error("Неверный номер порта: " + std::string(argv[i]));
            }
        }
        else if ((strcmp(argv[i], "-u") == 0 || strcmp(argv[i], "--user") == 0) && i + 1 < argc) {
            params.username = argv[++i];
        }
        else if ((strcmp(argv[i], "-w") == 0 || strcmp(argv[i], "--password") == 0) && i + 1 < argc) {
            params.password = argv[++i];
        }
        else if ((strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--config") == 0) && i + 1 < argc) {
            params.configFile = argv[++i];
        }
        else {
            throw std::runtime_error("Неизвестный параметр: " + std::string(argv[i]));
        }
    }
    // Проверка обязательных параметров
    if (params.serverAddress.empty()) {
        throw std::runtime_error("Требуется адрес сервера");
    }
    
    if (params.inputFile.empty()) {
        throw std::runtime_error("Требуется входной файл");
    }
    
    if (params.outputFile.empty()) {
        throw std::runtime_error("Требуется выходной файл");
    }
    
    return true;
}

std::string UserInterface::getHelp() const {
    std::string help = 
        "Клиент для векторных вычислений\n\n"
        "Использование: client [ОПЦИИ]\n\n"
        "Обязательные опции:\n"
        "  -a, --address АДРЕС    Адрес сервера\n"
        "  -i, --input ФАЙЛ       Входной текстовый файл с векторами\n"
        "  -o, --output ФАЙЛ      Выходной бинарный файл для результатов\n\n"
        "Дополнительные опции:\n"
        "  -p, --port ПОРТ        Порт сервера (по умолчанию: 33333)\n"
        "  -u, --user ИМЯ         Имя пользователя (по умолчанию: user)\n"
        "  -w, --password ПАРОЛЬ  Пароль (по умолчанию: P@ssW0rd)\n"
        "  -c, --config ФАЙЛ      Файл конфигурации с учетными данными (по умолчанию: config.txt)\n"
        "  -h, --help             Показать эту справку\n\n";
    
    return help;
}#include "UserInterface.h"
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <stdexcept>

UserInterface::UserInterface() {
    // Установка значений по умолчанию
    params.inputFile = "input.txt";
    params.outputFile = "output.bin";
    params.serverAddress = "127.0.0.1";
    params.serverPort = 33333;
    params.username = "user";
    params.password = "P@ssW0rd";
    params.configFile = "config.txt";
}

bool UserInterface::parseCommandLine(int argc, char** argv) {
    // Простой парсинг аргументов командной строки
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            return false;
        }
        else if ((strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--input") == 0) && i + 1 < argc) {
            params.inputFile = argv[++i];
        }
        else if ((strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) && i + 1 < argc) {
            params.outputFile = argv[++i];
        }
        else if ((strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--address") == 0) && i + 1 < argc) {
            params.serverAddress = argv[++i];
        }
        else if ((strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--port") == 0) && i + 1 < argc) {
            try {
                params.serverPort = std::stoi(argv[++i]);
                if (params.serverPort <= 0 || params.serverPort > 65535) {
                    throw std::out_of_range("Порт вне диапазона");
                }
            } catch (const std::exception& e) {
                throw std::runtime_error("Неверный номер порта: " + std::string(argv[i]));
            }
        }
        else if ((strcmp(argv[i], "-u") == 0 || strcmp(argv[i], "--user") == 0) && i + 1 < argc) {
            params.username = argv[++i];
        }
        else if ((strcmp(argv[i], "-w") == 0 || strcmp(argv[i], "--password") == 0) && i + 1 < argc) {
            params.password = argv[++i];
        }
        else if ((strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--config") == 0) && i + 1 < argc) {
            params.configFile = argv[++i];
        }
        else {
            throw std::runtime_error("Неизвестный параметр: " + std::string(argv[i]));
        }
    }
    
    // Проверка обязательных параметров
    if (params.serverAddress.empty()) {
        throw std::runtime_error("Требуется адрес сервера");
    }
    
    if (params.inputFile.empty()) {
        throw std::runtime_error("Требуется входной файл");
    }
    
    if (params.outputFile.empty()) {
        throw std::runtime_error("Требуется выходной файл");
    }
    
    return true;
}

std::string UserInterface::getHelp() const {
    std::string help = 
        "Клиент для векторных вычислений\n\n"
        "Использование: client [ОПЦИИ]\n\n"
        "Обязательные опции:\n"
        "  -a, --address АДРЕС    Адрес сервера\n"
        "  -i, --input ФАЙЛ       Входной текстовый файл с векторами\n"
        "  -o, --output ФАЙЛ      Выходной бинарный файл для результатов\n\n"
        "Дополнительные опции:\n"
        "  -p, --port ПОРТ        Порт сервера (по умолчанию: 33333)\n"
        "  -u, --user ИМЯ         Имя пользователя (по умолчанию: user)\n"
        "  -w, --password ПАРОЛЬ  Пароль (по умолчанию: P@ssW0rd)\n"
        "  -c, --config ФАЙЛ      Файл конфигурации с учетными данными (по умолчанию: config.txt)\n"
        "  -h, --help             Показать эту справку\n\n";
    
    return help;
}