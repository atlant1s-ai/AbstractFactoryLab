// Конкретний продукт "SMS" + конкретний творець SmsSender.

#include "NotificationSender.h"
#include "TextUtils.h"

namespace Notify {
namespace {

class SmsNotification : public INotification {
public:
    std::string channelName() const override { return "SMS"; }
    std::string recipientHint() const override { return "номер телефону"; }
    std::string recipientExample() const override { return "+380501234567"; }

    bool validateRecipient(const std::string& r, std::string& error) const override
    {
        std::size_t digits = 0;
        bool ok = !r.empty() && r[0] == '+';
        for (std::size_t i = 1; ok && i < r.size(); ++i) {
            if (Text::isDigit(r[i])) ++digits;
            else if (r[i] != ' ' && r[i] != '-') ok = false;
        }
        ok = ok && digits >= 10 && digits <= 15;
        if (!ok) error = "Номер має бути у міжнародному форматі (приклад: +380501234567)";
        return ok;
    }

    std::string format(const Message& m, const std::string& /*recipient*/) const override
    {
        // SMS коротке: без вітань і підпису, лише суть.
        return m.sender + ": " + m.title + ". " + m.text;
    }

    std::vector<std::string> transmit(const std::string& recipient,
                                      const std::string& payload) const override
    {
        // GSM-7: 160 символів в одній SMS (153 у складеній);
        // UCS-2 (кирилиця): 70 символів (67 у складеній).
        const bool gsm = Text::isAscii(payload);
        const std::size_t len = Text::length(payload);
        const std::size_t single = gsm ? 160 : 70;
        const std::size_t multi = gsm ? 153 : 67;
        const std::size_t parts = len <= single ? 1 : (len + multi - 1) / multi;

        std::vector<std::string> steps;
        steps.push_back(std::string("Кодування: ") +
                        (gsm ? "GSM-7 (латиниця), до 160 символів в одній SMS"
                             : "UCS-2 (є кирилиця), до 70 символів в одній SMS"));
        steps.push_back("Довжина " + std::to_string(len) + " символів -> " +
                        std::to_string(parts) + " SMS");
        steps.push_back("SMS-шлюз: відправник \"NotifyLab\", отримувач " + recipient);
        for (std::size_t i = 1; i <= parts; ++i)
            steps.push_back("SMS-шлюз: частину " + std::to_string(i) + "/" +
                            std::to_string(parts) + " передано оператору");
        steps.push_back("Оператор: статус DELIVERED — SMS доставлено на телефон");
        return steps;
    }
};

} // namespace

std::unique_ptr<INotification> SmsSender::createNotification() const
{
    return std::make_unique<SmsNotification>();
}

} // namespace Notify
