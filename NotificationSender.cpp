#include "NotificationSender.h"

#include <atomic>
#include <cstdio>

#include "TextUtils.h"

namespace Notify {

namespace {
std::atomic<unsigned> g_counter{1000};

std::string makeMessageId()
{
    char buf[32];
    std::snprintf(buf, sizeof(buf), "MSG-%06u", g_counter.fetch_add(1) + 1);
    return buf;
}
} // namespace

DeliveryReport NotificationSender::send(const Message& message,
                                        const std::string& recipient) const
{
    DeliveryReport report;
    report.recipient = recipient;

    // 1. Творець не знає, який саме продукт буде створено, —
    //    це вирішує підклас через фабричний метод.
    report.steps.push_back("Викликано фабричний метод createNotification()");
    std::unique_ptr<INotification> notification = createNotification();
    report.channel = notification->channelName();
    report.steps.push_back("Створено об'єкт-продукт: " + report.channel);

    // 2. Перевірка отримувача — правила свої для кожного каналу.
    std::string error;
    if (!notification->validateRecipient(recipient, error)) {
        report.error = error;
        report.steps.push_back("Перевірка отримувача \"" + recipient + "\": ПОМИЛКА");
        return report;
    }
    report.steps.push_back("Перевірка отримувача \"" + recipient + "\": OK");

    // 3. Формування повідомлення у форматі каналу.
    report.payload = notification->format(message, recipient);
    report.steps.push_back("Повідомлення сформовано (" +
                           std::to_string(Text::length(report.payload)) + " символів)");
    report.payloadAfterStep = report.steps.size();

    // 4. Відправлення.
    for (const std::string& step : notification->transmit(recipient, report.payload))
        report.steps.push_back(step);

    report.messageId = makeMessageId();
    report.success = true;
    return report;
}

ChannelInfo NotificationSender::channelInfo() const
{
    std::unique_ptr<INotification> notification = createNotification();
    return { notification->channelName(),
             notification->recipientHint(),
             notification->recipientExample() };
}

} // namespace Notify
