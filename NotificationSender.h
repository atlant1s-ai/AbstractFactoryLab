#pragma once

#include <memory>
#include <string>

#include "Export.h"
#include "Message.h"
#include "Notification.h"

// =====================================================================
//  ТВОРЕЦЬ (Creator)
//  Містить основну бізнес-логіку — send(): створити повідомлення,
//  перевірити отримувача, сформувати текст і відправити.
//  Яке саме повідомлення створити, вирішує ФАБРИЧНИЙ МЕТОД
//  createNotification(), який перевизначають підкласи.
// =====================================================================

namespace Notify {

class NOTIFY_API NotificationSender {
public:
    virtual ~NotificationSender() = default;

    // Шаблон процесу однаковий для всіх каналів і від них не залежить.
    DeliveryReport send(const Message& message, const std::string& recipient) const;

    // Опис каналу (теж отримується через фабричний метод).
    ChannelInfo channelInfo() const;

protected:
    // ФАБРИЧНИЙ МЕТОД
    virtual std::unique_ptr<INotification> createNotification() const = 0;
};

// =====================================================================
//  КОНКРЕТНІ ТВОРЦІ
//  Кожен перевизначає лише фабричний метод і повертає свій продукт.
// =====================================================================

class NOTIFY_API EmailSender : public NotificationSender {
protected:
    std::unique_ptr<INotification> createNotification() const override;
};

class NOTIFY_API SmsSender : public NotificationSender {
protected:
    std::unique_ptr<INotification> createNotification() const override;
};

class NOTIFY_API PushSender : public NotificationSender {
protected:
    std::unique_ptr<INotification> createNotification() const override;
};

class NOTIFY_API MessengerSender : public NotificationSender {
protected:
    std::unique_ptr<INotification> createNotification() const override;
};

} // namespace Notify
