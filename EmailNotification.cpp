// Конкретний продукт "Електронний лист" + конкретний творець EmailSender.

#include "NotificationSender.h"
#include "TextUtils.h"

namespace Notify {
namespace {

class EmailNotification : public INotification {
public:
    std::string channelName() const override { return "Електронний лист"; }
    std::string recipientHint() const override { return "email-адреса"; }
    std::string recipientExample() const override { return "student@example.com"; }

    bool validateRecipient(const std::string& r, std::string& error) const override
    {
        const auto at = r.find('@');
        const bool ok = at != std::string::npos && at > 0 &&
                        r.find('@', at + 1) == std::string::npos &&
                        r.find('.', at) != std::string::npos &&
                        r.back() != '.' && r.find(' ') == std::string::npos;
        if (!ok) error = "Некоректна email-адреса (приклад: student@example.com)";
        return ok;
    }

    std::string format(const Message& m, const std::string& recipient) const override
    {
        return "From: " + m.sender + " <noreply@notify.lab>\n"
               "To: " + recipient + "\n"
               "Subject: " + m.title + "\n"
               "Content-Type: text/plain; charset=UTF-8\n"
               "\n"
               "Доброго дня!\n"
               "\n" +
               m.text + "\n"
               "\n"
               "--\n"
               "З повагою, " + m.sender;
    }

    std::vector<std::string> transmit(const std::string& recipient,
                                      const std::string& payload) const override
    {
        return {
            "SMTP: з'єднання з smtp.notify.lab:587",
            "SMTP: STARTTLS — канал зашифровано",
            "SMTP: MAIL FROM:<noreply@notify.lab>",
            "SMTP: RCPT TO:<" + recipient + ">",
            "SMTP: DATA — передано " + std::to_string(payload.size()) + " байт",
            "SMTP: 250 OK — лист прийнято до черги доставки",
        };
    }
};

} // namespace

std::unique_ptr<INotification> EmailSender::createNotification() const
{
    return std::make_unique<EmailNotification>();
}

} // namespace Notify
