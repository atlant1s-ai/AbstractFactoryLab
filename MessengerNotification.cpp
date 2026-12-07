// Конкретний продукт "Повідомлення в месенджері" + конкретний творець MessengerSender.

#include "NotificationSender.h"
#include "TextUtils.h"

namespace Notify {
namespace {

class MessengerNotification : public INotification {
public:
    std::string channelName() const override { return "Повідомлення в месенджері"; }
    std::string recipientHint() const override { return "@нікнейм"; }
    std::string recipientExample() const override { return "@student_kpz"; }

    bool validateRecipient(const std::string& r, std::string& error) const override
    {
        bool ok = r.size() >= 6 && r.size() <= 33 && r[0] == '@';
        for (std::size_t i = 1; ok && i < r.size(); ++i)
            if (!Text::isLatinOrDigit(r[i]) && r[i] != '_') ok = false;
        if (!ok) error = "Нікнейм: @ і 5-32 латинські літери, цифри або _ (приклад: @student_kpz)";
        return ok;
    }

    std::string format(const Message& m, const std::string& /*recipient*/) const override
    {
        // Розмітка Markdown: *жирний*, _курсив_.
        return "*" + m.title + "*\n" +
               m.text + "\n"
               "\n"
               "_" + m.sender + " · бот сповіщень_";
    }

    std::vector<std::string> transmit(const std::string& recipient,
                                      const std::string& /*payload*/) const override
    {
        return {
            "Bot API: пошук чату з користувачем " + recipient,
            "Bot API: sendMessage (parse_mode = Markdown)",
            "Месенджер: повідомлення доставлено в чат",
            "Месенджер: статус \"прочитано\"",
        };
    }
};

} // namespace

std::unique_ptr<INotification> MessengerSender::createNotification() const
{
    return std::make_unique<MessengerNotification>();
}

} // namespace Notify
