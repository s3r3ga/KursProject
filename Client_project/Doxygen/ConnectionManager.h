/**
 * @file ConnectionManager.h
 * @author Ходжаев С.А.
 * @version 1.0
 * @date 2025
 * @copyright ПГУ
 * @brief Заголовочный файл класса ConnectionManager
 * @details Управление сетевыми соединениями с сервером
 */

#pragma once
#include <string>
#include <vector>
#include <cstdint>

/**
 * @class ConnectionManager
 * @brief Класс для управления сетевым соединением
 * 
 * @details Обеспечивает установку, поддержку и разрыв соединения,
 *          а также отправку и прием различных типов данных
 * 
 * @note Использует сокеты BSD для сетевого взаимодействия
 * @warning Требует корректного закрытия соединения
 */
class ConnectionManager {
private:
    int socket_fd;  ///< Дескриптор сокета для соединения
    
public:
    /**
     * @brief Конструктор по умолчанию
     */
    ConnectionManager();
    
    /**
     * @brief Деструктор
     * @details Автоматически закрывает соединение при уничтожении объекта
     */
    ~ConnectionManager();
    
    /**
     * @brief Устанавливает соединение с сервером
     * 
     * @param address IP-адрес или доменное имя сервера
     * @param port Номер порта сервера
     * @return bool true - соединение установлено, false - ошибка
     * 
     * @exception std::runtime_error При неверных параметрах
     * @exception std::system_error При ошибках сокетов
     */
    bool connect(const std::string& address, int port);
    
    /**
     * @brief Закрывает соединение с сервером
     */
    void disconnect();
    
    /**
     * @brief Отправляет произвольные данные
     * 
     * @param data Указатель на данные для отправки
     * @param size Размер данных в байтах
     * 
     * @exception std::runtime_error Если сокет не подключен
     * @exception std::system_error При ошибках отправки
     */
    void sendData(const void* data, size_t size);
    
    /**
     * @brief Принимает данные в буфер
     * 
     * @param buffer Указатель на буфер для приема
     * @param size Максимальный размер буфера
     * @return size_t Количество фактически принятых байт
     * 
     * @exception std::runtime_error Если сокет не подключен
     * @exception std::system_error При ошибках приема
     */
    size_t receiveData(void* buffer, size_t size);
    
    /**
     * @brief Отправляет строку
     * 
     * @param str Строка для отправки
     * 
     * @exception std::runtime_error Если строка превышает 1MB
     * @details Отправляет сначала длину строки (uint32_t), затем саму строку
     */
    void sendString(const std::string& str);
    
    /**
     * @brief Принимает строку
     * 
     * @return std::string Принятая строка
     * 
     * @exception std::runtime_error Если принятая строка превышает 1MB
     * @details Сначала принимает длину строки, затем саму строку
     */
    std::string receiveString();
    
    /**
     * @brief Отправляет 32-битное беззнаковое целое
     * 
     * @param value Значение для отправки
     * 
     * @details Конвертирует в сетевой порядок байт (big-endian)
     */
    void sendUint32(uint32_t value);
    
    /**
     * @brief Принимает 32-битное беззнаковое целое
     * 
     * @return uint32_t Принятое значение
     * 
     * @exception std::runtime_error Если не удалось получить полное значение
     * @details Конвертирует из сетевого порядка байт
     */
    uint32_t receiveUint32();
    
    /**
     * @brief Отправляет вектор 64-битных целых
     * 
     * @param vector Вектор для отправки
     * 
     * @exception std::runtime_error Если вектор превышает 1,000,000 элементов
     * @details Отправляет сначала размер вектора, затем данные
     */
    void sendVector(const std::vector<uint64_t>& vector);
    
    /**
     * @brief Принимает вектор 64-битных целых
     * 
     * @return std::vector<uint64_t> Принятый вектор
     * 
     * @exception std::runtime_error Если вектор превышает 1,000,000 элементов
     * @details Сначала принимает размер вектора, затем данные
     */
    std::vector<uint64_t> receiveVector();
};
