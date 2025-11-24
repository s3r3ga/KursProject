#pragma once
#include <string>

class Authenticator {
public:
    // Обработка соли от сервера и формирование хеша
    std::string processSaltAndCreateHash(const std::string& salt, const std::string& password);
    
    // Проверка финального ответа от сервера
    bool processAuthResult(const std::string& response);
    
private:
    // Вычисление SHA-1 хеша
    std::string computeSHA1Hash(const std::string& data);
};