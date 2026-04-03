#pragma once

#ifndef WEB_COMMON_COMMON_H_
#define WEB_COMMON_COMMON_H_

#include <string>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace web_common
{

using SessionId = std::string;
using PackageBody = std::vector<std::byte>;



enum class TypePackage : uint8_t
{
    UNKNOWN = 0,
    MESSAGE,
    DATA,
    COMMAND
};


enum class SessionType : uint8_t
{
    UNKNOWN = 0,
    TCP,
    UDP
};

enum class SessionStatus : uint8_t
{
    UNKNOWN = 0,    // Начальное состояние (объект создан, но не инициализирован)
    STARTING,       // Процесс открытия сокета / хендшейка
    ESTABLISHED,    // Соединение есть, но протокольный обмен (авторизация) не завершен
    AUTHENTICATING, // Проверка токена/логина (ожидание ответа от БД)
    ACTIVE,         // Полностью рабочая сессия, можно слать сообщения
    CLOSING,        // Инициировано закрытие (отправляем прощальный пакет)
    CLOSED,         // Соединение разорвано корректно
    FAILED          // Сессия упала с ошибкой (таймаут, битый пакет)
};

}

#endif