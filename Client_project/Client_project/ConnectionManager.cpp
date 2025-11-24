#include "ConnectionManager.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>
#include <iostream>

ConnectionManager::ConnectionManager() : socket_fd(-1) {}

ConnectionManager::~ConnectionManager() {
    disconnect();
}

bool ConnectionManager::connect(const std::string& address, int port) {
    // Создание сокета
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        throw std::system_error(errno, std::generic_category(), "socket creation failed");
    }
    
    // Подготовка адреса сервера
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    if (inet_pton(AF_INET, address.c_str(), &server_addr.sin_addr) <= 0) {
        close(socket_fd);
        socket_fd = -1;
        throw std::runtime_error("Invalid address: " + address);
    }
    
    // Установка таймаута приема (3 минуты)
    struct timeval timeout{180, 0};
    setsockopt(socket_fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    
    // Установка соединения
    if (::connect(socket_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0) {
        close(socket_fd);
        socket_fd = -1;
        return false;
    }
    
    return true;
}

void ConnectionManager::sendData(const void* data, size_t size) {
    ssize_t total_sent = 0;
    const char* buffer = static_cast<const char*>(data);
    
    while (total_sent < size) {
        ssize_t sent = send(socket_fd, buffer + total_sent, size - total_sent, 0);
        if (sent == -1) {
            throw std::system_error(errno, std::generic_category(), "send failed");
        }
        total_sent += sent;
    }
}

size_t ConnectionManager::receiveData(void* buffer, size_t size) {
    ssize_t received = recv(socket_fd, buffer, size, 0);
    if (received == -1) {
        throw std::system_error(errno, std::generic_category(), "receive failed");
    }
    return static_cast<size_t>(received);
}

void ConnectionManager::disconnect() {
    if (socket_fd != -1) {
        close(socket_fd);
        socket_fd = -1;
    }
}

// Вспомогательные методы для работы со строками
void ConnectionManager::sendString(const std::string& str) {
    // Сначала отправляем длину строки
    uint32_t length = static_cast<uint32_t>(str.length());
    sendUint32(length);
    
    // Затем саму строку
    if (length > 0) {
        sendData(str.data(), length);
    }
}

std::string ConnectionManager::receiveString() {
    // Сначала получаем длину строки
    uint32_t length = receiveUint32();
    
    if (length == 0) {
        return "";
    }
    
    // Затем саму строку
    std::string str(length, '\0');
    size_t total_received = 0;
    
    while (total_received < length) {
        size_t received = receiveData(&str[total_received], length - total_received);
        total_received += received;
    }
    
    return str;
}

// Методы для работы с uint32_t
void ConnectionManager::sendUint32(uint32_t value) {
    uint32_t network_value = htonl(value);
    sendData(&network_value, sizeof(network_value));
}

uint32_t ConnectionManager::receiveUint32() {
    uint32_t network_value;
    size_t received = receiveData(&network_value, sizeof(network_value));
    
    if (received != sizeof(network_value)) {
        throw std::runtime_error("Failed to receive uint32");
    }
    
    return ntohl(network_value);
}

// Методы для работы с векторами uint64_t
void ConnectionManager::sendVector(const std::vector<uint64_t>& vector) {
    // Сначала отправляем размер вектора
    sendUint32(static_cast<uint32_t>(vector.size()));
    
    // Затем данные вектора
    if (!vector.empty()) {
        // Конвертируем в сетевой порядок байт
        std::vector<uint64_t> network_vector;
        network_vector.reserve(vector.size());
        
        for (uint64_t value : vector) {
            network_vector.push_back(htobe64(value));
        }
        
        sendData(network_vector.data(), network_vector.size() * sizeof(uint64_t));
    }
}

std::vector<uint64_t> ConnectionManager::receiveVector() {
    // Сначала получаем размер вектора
    uint32_t size = receiveUint32();
    
    if (size == 0) {
        return {};
    }
    
    // Затем данные вектора
    std::vector<uint64_t> vector(size);
    size_t total_bytes = size * sizeof(uint64_t);
    size_t total_received = 0;
    
    while (total_received < total_bytes) {
        size_t received = receiveData(
            reinterpret_cast<char*>(vector.data()) + total_received, 
            total_bytes - total_received
        );
        total_received += received;
    }
    
    // Конвертируем из сетевого порядка байт в хостовый
    for (uint64_t& value : vector) {
        value = be64toh(value);
    }
    
    return vector;
}