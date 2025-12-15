/**
 * @file ConnectionManager.cpp
 * @author Ходжаев С.А.
 * @version 1.0
 * @date 2025
 * @copyright ПГУ
 * @brief Реализация класса ConnectionManager
 * @details Содержит методы для работы с сетевым соединением
 */

#include "ConnectionManager.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>
#include <iostream>
#include <system_error>

/**
 * @brief Конструктор по умолчанию
 * 
 * @details Инициализирует дескриптор сокета значением -1 (не подключен)
 */
ConnectionManager::ConnectionManager() : socket_fd(-1) {}

/**
 * @brief Деструктор
 * 
 * @details Автоматически закрывает соединение при уничтожении объекта
 */
ConnectionManager::~ConnectionManager() {
    disconnect();
}

/**
 * @brief Устанавливает соединение с сервером
 * 
 * @param address Адрес сервера (IPv4 или доменное имя)
 * @param port Номер порта (1-65535)
 * @return bool Всегда возвращает true при успешном подключении
 * 
 * @exception std::runtime_error При неверных параметрах адреса или порта
 * @exception std::system_error При ошибках создания или настройки сокета
 * @exception std::system_error При ошибке подключения
 * 
 * @details Этапы подключения:
 *          1. Проверка параметров
 *          2. Создание сокета
 *          3. Настройка адреса сервера
 *          4. Установка таймаута приема (180 секунд)
 *          5. Подключение к серверу
 */
bool ConnectionManager::connect(const std::string& address, int port) {
    if (address.empty()) {
        throw std::runtime_error("Пустой адрес сервера");
    }

    if (port <= 0 || port > 65535) {
        throw std::runtime_error("Неверный номер порта: " + std::to_string(port));
    }
    
    // Создание сокета
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        throw std::system_error(errno, std::generic_category(), "Ошибка создания сокета");
    }
    
    // Подготовка адреса сервера
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    if (inet_pton(AF_INET, address.c_str(), &server_addr.sin_addr) <= 0) {
        close(socket_fd);
        socket_fd = -1;
        throw std::runtime_error("Неверный адрес сервера: " + address);
    }
    
    // Установка таймаута приема
    struct timeval timeout{180, 0};
    if (setsockopt(socket_fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        close(socket_fd);
        socket_fd = -1;
        throw std::system_error(errno, std::generic_category(), "Ошибка установки таймаута сокета");
    }
    
    std::cout << "Подключение к " << address << ":" << port << "..." << std::endl;
    
    // Установка соединения
    if (::connect(socket_fd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0) {
        int err = errno;
        close(socket_fd);
        socket_fd = -1;
        throw std::system_error(err, std::generic_category(), 
                               "Ошибка подключения к " + address + ":" + std::to_string(port));
    }
    
    std::cout << "Соединение успешно установлено" << std::endl;
    return true;
}

/**
 * @brief Отправляет произвольные данные через сокет
 * 
 * @param data Указатель на данные для отправки
 * @param size Размер данных в байтах
 * 
 * @exception std::runtime_error Если сокет не подключен или данные некорректны
 * @exception std::runtime_error Если соединение закрыто во время отправки
 * @exception std::system_error При ошибках отправки
 * 
 * @details Отправляет данные частями до полной отправки всего объема
 */
void ConnectionManager::sendData(const void* data, size_t size) {
    if (socket_fd == -1) {
        throw std::runtime_error("Сокет не подключен");
    }
    
    if (data == nullptr && size > 0) {
        throw std::runtime_error("Неверный указатель на данные");
    }
    
    ssize_t total_sent = 0;
    const char* buffer = static_cast<const char*>(data);
    
    while (total_sent < static_cast<ssize_t>(size)) {
        ssize_t sent = send(socket_fd, buffer + total_sent, size - total_sent, 0);
        if (sent == -1) {
            throw std::system_error(errno, std::generic_category(), "Ошибка отправки данных");
        }
        if (sent == 0) {
            throw std::runtime_error("Соединение закрыто удаленным хостом во время отправки");
        }
        total_sent += sent;
    }
}

/**
 * @brief Принимает данные в буфер
 * 
 * @param buffer Указатель на буфер для приема
 * @param size Максимальный размер буфера
 * @return size_t Количество фактически принятых байт
 * 
 * @exception std::runtime_error Если сокет не подключен или буфер некорректен
 * @exception std::runtime_error Если соединение закрыто удаленным хостом
 * @exception std::system_error При ошибках приема
 */
size_t ConnectionManager::receiveData(void* buffer, size_t size) {
    if (socket_fd == -1) {
        throw std::runtime_error("Сокет не подключен");
    }
    
    if (buffer == nullptr && size > 0) {
        throw std::runtime_error("Неверный указатель на буфер");
    }
    
    ssize_t received = recv(socket_fd, buffer, size, 0);
    if (received == -1) {
        throw std::system_error(errno, std::generic_category(), "Ошибка приема данных");
    }
    if (received == 0) {
        throw std::runtime_error("Соединение закрыто удаленным хостом");
    }
    
    return static_cast<size_t>(received);
}

/**
 * @brief Закрывает соединение
 * 
 * @details Безопасно закрывает сокет и сбрасывает дескриптор
 */
void ConnectionManager::disconnect() {
    if (socket_fd != -1) {
        close(socket_fd);
        socket_fd = -1;
        std::cout << "Соединение закрыто" << std::endl;
    }
}

/**
 * @brief Отправляет строку
 * 
 * @param str Строка для отправки
 * 
 * @exception std::runtime_error Если строка превышает 1MB
 * 
 * @details Протокол отправки:
 *          1. Отправляет длину строки как uint32_t
 *          2. Отправляет содержимое строки
 */
void ConnectionManager::sendString(const std::string& str) {
    if (str.length() > 1024 * 1024) { // Ограничение 1MB
        throw std::runtime_error("Строка слишком длинная для отправки");
    }
    
    // Сначала отправляем длину строки
    uint32_t length = static_cast<uint32_t>(str.length());
    sendUint32(length);
    
    // Затем саму строку
    if (length > 0) {
        sendData(str.data(), length);
    }
}

/**
 * @brief Принимает строку
 * 
 * @return std::string Принятая строка
 * 
 * @exception std::runtime_error Если строка превышает 1MB
 * 
 * @details Протокол приема:
 *          1. Принимает длину строки как uint32_t
 *          2. Принимает содержимое строки
 */
std::string ConnectionManager::receiveString() {
    // Сначала получаем длину строки
    uint32_t length = receiveUint32();
    
    if (length == 0) {
        return "";
    }
    
    if (length > 1024 * 1024) { // Ограничение 1MB
        throw std::runtime_error("Полученная строка слишком длинная: " + std::to_string(length));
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

/**
 * @brief Отправляет 32-битное беззнаковое целое
 * 
 * @param value Значение для отправки
 * 
 * @details Конвертирует в сетевой порядок байт перед отправкой
 */
void ConnectionManager::sendUint32(uint32_t value) {
    uint32_t network_value = htonl(value);
    sendData(&network_value, sizeof(network_value));
}

/**
 * @brief Принимает 32-битное беззнаковое целое
 * 
 * @return uint32_t Принятое значение
 * 
 * @exception std::runtime_error Если не удалось получить полное значение
 * 
 * @details Конвертирует из сетевого порядка байт после приема
 */
uint32_t ConnectionManager::receiveUint32() {
    uint32_t network_value;
    size_t received = receiveData(&network_value, sizeof(network_value));
    
    if (received != sizeof(network_value)) {
        throw std::runtime_error("Не удалось получить полное значение uint32");
    }
    
    return ntohl(network_value);
}

/**
 * @brief Отправляет вектор 64-битных целых
 * 
 * @param vector Вектор для отправки
 * 
 * @exception std::runtime_error Если вектор превышает 1,000,000 элементов
 * 
 * @details Протокол отправки:
 *          1. Отправляет размер вектора как uint32_t
 *          2. Конвертирует каждый элемент в сетевой порядок байт
 *          3. Отправляет данные вектора
 */
void ConnectionManager::sendVector(const std::vector<uint64_t>& vector) {
    if (vector.size() > 1000000) { // Разумное ограничение
        throw std::runtime_error("Вектор слишком большой для отправки");
    }
    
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

/**
 * @brief Принимает вектор 64-битных целых
 * 
 * @return std::vector<uint64_t> Принятый вектор
 * 
 * @exception std::runtime_error Если вектор превышает 1,000,000 элементов
 * 
 * @details Протокол приема:
 *          1. Принимает размер вектора как uint32_t
 *          2. Принимает данные вектора
 *          3. Конвертирует каждый элемент из сетевого порядка байт
 */
std::vector<uint64_t> ConnectionManager::receiveVector() {
    // Сначала получаем размер вектора
    uint32_t size = receiveUint32();
    
    if (size == 0) {
        return {};
    }
    
    if (size > 1000000) { 
        throw std::runtime_error("Полученный вектор слишком большой: " + std::to_string(size));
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
