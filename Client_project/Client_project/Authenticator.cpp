#include "Authenticator.h"
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <iostream>

std::string Authenticator::computeSHA1Hash(const std::string& data) {
    unsigned char hash[SHA_DIGEST_LENGTH];
    
    SHA1(reinterpret_cast<const unsigned char*>(data.c_str()), data.size(), hash);
    
    std::stringstream ss;
    for (int i = 0; i < SHA_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash[i]);
    }
    
    std::cout << "Вычислен SHA-1 хеш для данных длиной " << data.length() << " байт" << std::endl;
    
    return ss.str();
}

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

bool Authenticator::processAuthResult(const std::string& response) {
    if (response.empty()) {
        throw std::runtime_error("Пустой ответ аутентификации от сервера");
    }
    
    bool result = (response == "OK");
    std::cout << "Результат аутентификации: " << response << " -> " << (result ? "УСПЕХ" : "НЕУДАЧА") << std::endl;
    return result;
}