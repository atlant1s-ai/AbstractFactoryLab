#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace Notify {

// Вхідні дані: що саме треба повідомити користувачу.
struct Message {
    std::string sender;   // від кого (назва сервісу)
    std::string title;    // тема / заголовок
    std::string text;     // основний текст
};

// Інформація про канал (для підказок у клієнті).
struct ChannelInfo {
    std::string name;              // "Електронний лист", "SMS", ...
    std::string recipientHint;     // що вводити як отримувача
    std::string recipientExample;  // приклад отримувача
};

// Результат роботи: як формувалось і відправлялось повідомлення.
struct DeliveryReport {
    bool success = false;
    std::string channel;
    std::string recipient;
    std::string payload;              // готове повідомлення в форматі каналу
    std::vector<std::string> steps;   // кроки процесу формування та відправлення
    std::size_t payloadAfterStep = 0; // після якого кроку показати payload
    std::string messageId;
    std::string error;
};

} // namespace Notify
