#pragma once
#include <string>
#include <vector>
#include <cstdint>

class ConnectionManager {
private:
    int socket_fd;  
    
public:
    ConnectionManager();
    ~ConnectionManager();
    
    // Основные методы соединения
    bool connect(const std::string& address, int port);
    void disconnect();
    
    // Базовые методы отправки/приема данных
    void sendData(const void* data, size_t size);
    size_t receiveData(void* buffer, size_t size);
    
    // Специализированные методы для различных типов данных
    void sendString(const std::string& str);
    std::string receiveString();
    void sendUint32(uint32_t value);
    uint32_t receiveUint32();
    void sendVector(const std::vector<uint64_t>& vector);
    std::vector<uint64_t> receiveVector();
};