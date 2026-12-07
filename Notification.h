#pragma once

#include <string>
#include <vector>

#include "Message.h"

// =====================================================================
//  ПРОДУКТ
//  Спільний інтерфейс для всіх видів повідомлень, які може створити
//  фабричний метод. Конкретні продукти (EmailNotification,
//  SmsNotification, PushNotification, MessengerNotification) сховані
//  всередині DLL і клієнту не видні.
// =====================================================================

namespace Notify {

class INotification {
public:
    virtual ~INotification() = default;

    virtual std::string channelName() const = 0;
    virtual std::string recipientHint() const = 0;
    virtual std::string recipientExample() const = 0;

    // Перевірка адреси отримувача (email, телефон, токен пристрою, @нік).
    virtual bool validateRecipient(const std::string& recipient,
                                   std::string& error) const = 0;

    // Формування повідомлення у форматі конкретного каналу.
    virtual std::string format(const Message& message,
                               const std::string& recipient) const = 0;

    // Відправлення (імітація): повертає кроки, які виконав канал.
    virtual std::vector<std::string> transmit(const std::string& recipient,
                                              const std::string& payload) const = 0;
};

} // namespace Notify
