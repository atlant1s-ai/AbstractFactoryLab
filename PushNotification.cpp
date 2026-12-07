// Конкретний продукт "Push-сповіщення" + конкретний творець PushSender.

#include "NotificationSender.h"
#include "TextUtils.h"

namespace Notify {
namespace {

class PushNotification : public INotification {
public:
    static constexpr std::size_t kMaxBody = 100;

    std::string channelName() const override { return "Push-сповіщення"; }
    std::string recipientHint() const override { return "токен пристрою"; }
    std::string recipientExample() const override { return "device-7f3a9c21"; }

    bool validateRecipient(const std::string& r, std::string& error) const override
    {
        bool ok = r.size() >= 8;
        for (char c : r)
            if (!Text::isLatinOrDigit(c) && c != '-' && c != '_') ok = false;
        if (!ok) error = "Токен пристрою: щонайменше 8 латинських літер/цифр (приклад: device-7f3a9c21)";
        return ok;
    }

    std::string format(const Message& m, const std::string& recipient) const override
    {
        // Push показується на екрані телефону, тому текст скорочується.
        const std::string body = Text::truncate(m.text, kMaxBody);
        return "{\n"
               "  \"to\": \"" + Text::jsonEscape(recipient) + "\",\n"
               "  \"notification\": {\n"
               "    \"title\": \"" + Text::jsonEscape(m.sender + ": " + m.title) + "\",\n"
               "    \"body\": \"" + Text::jsonEscape(body) + "\",\n"
               "    \"sound\": \"default\",\n"
               "    \"badge\": 1\n"
               "  }\n"
               "}";
    }

    std::vector<std::string> transmit(const std::string& recipient,
                                      const std::string& payload) const override
    {
        return {
            "Push-сервер: автентифікація застосунку за API-ключем",
            "Push-сервер: пристрій " + recipient + " знайдено, статус online",
            "Push-сервер: передано JSON-пакет (" + std::to_string(payload.size()) + " байт)",
            "Пристрій: сповіщення показано на екрані блокування",
        };
    }
};

} // namespace

std::unique_ptr<INotification> PushSender::createNotification() const
{
    return std::make_unique<PushNotification>();
}

} // namespace Notify
