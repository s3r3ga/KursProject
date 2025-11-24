#pragma once
#include <string>
using namespace std;
class Authenticator {
public:
    // Обработка соли от сервера и создание хеша
    string processSaltAndCreateHash(const string& salt, const string& password);
    
    // Проверка финального ответа от сервера
    bool processAuthResult(const string& response);
    
private:
    // Вычисление SHA-1 хеша 
    string computeSHA1Hash(const string& data);
};