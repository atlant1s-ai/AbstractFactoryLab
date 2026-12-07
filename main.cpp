// Консольний застосунок, який використовує бібліотеку NotificationLib.dll.
// Варіант 24: повідомлення електронною поштою, SMS, push або в месенджері.
//
// Використання:
//   NotificationApp.exe            — інтерактивне меню
//   NotificationApp.exe demo       — відправити приклад усіма каналами

#include <iostream>
#include <memory>
#include <string>

#include "NotificationSender.h"
#include "ConsoleIO.h"

using namespace Notify;

// ---------------------------------------------------------------------
// Єдине місце, де клієнт знає про конкретних творців.
// Далі програма працює лише з базовим класом NotificationSender.
// ---------------------------------------------------------------------
static std::unique_ptr<NotificationSender> createSender(int choice)
{
    switch (choice) {
    case 1: return std::make_unique<EmailSender>();
    case 2: return std::make_unique<SmsSender>();
    case 3: return std::make_unique<PushSender>();
    case 4: return std::make_unique<MessengerSender>();
    default: return nullptr;
    }
}

static const Message kDefaultMessage{
    "Notify Lab",
    "Нагадування про оплату",
    "Ваш рахунок №1024 на суму 450 грн очікує на оплату до 15 грудня."
};

static void printPayload(const std::string& payload)
{
    std::cout << "      +------------------------------------------------------------\n";
    std::size_t start = 0;
    while (true) {
        const std::size_t end = payload.find('\n', start);
        std::cout << "      | " << payload.substr(start, end - start) << '\n';
        if (end == std::string::npos) break;
        start = end + 1;
    }
    std::cout << "      +------------------------------------------------------------\n";
}

// Показ процесу формування та відправлення крок за кроком.
static void printReport(const DeliveryReport& report)
{
    for (std::size_t i = 0; i < report.steps.size(); ++i) {
        delayMs(350);
        std::cout << "  [" << (i + 1) << "] " << report.steps[i] << '\n';
        if (report.success && i + 1 == report.payloadAfterStep) {
            delayMs(250);
            printPayload(report.payload);
        }
    }
    delayMs(300);
    if (report.success)
        std::cout << "  РЕЗУЛЬТАТ: відправлено успішно, ID повідомлення " << report.messageId << "\n";
    else
        std::cout << "  РЕЗУЛЬТАТ: не відправлено. " << report.error << "\n";
}

// Клієнтський код: працює з будь-яким творцем через базовий клас.
static void notifyUser(const NotificationSender& sender,
                       const Message& message,
                       const std::string& recipient)
{
    const ChannelInfo info = sender.channelInfo();
    std::cout << "\n=== Канал: " << info.name << " ===\n";
    std::cout << "  Отримувач: " << recipient << "\n";
    std::cout << "  Тема: " << message.title << "\n\n";
    printReport(sender.send(message, recipient));
}

static std::string ask(const std::string& prompt, const std::string& defaultValue, bool& eof)
{
    std::cout << prompt << " [Enter = " << defaultValue << "]: " << std::flush;
    const auto line = readLine();
    if (!line) { eof = true; return defaultValue; }
    return line->empty() ? defaultValue : *line;
}

static void runDemo()
{
    for (int choice = 1; choice <= 4; ++choice) {
        const auto sender = createSender(choice);
        notifyUser(*sender, kDefaultMessage, sender->channelInfo().recipientExample);
    }
}

int main(int argc, char* argv[])
{
    setupConsole();

    std::cout << "Лабораторна робота: патерн \"Фабричний метод\" (варіант 24)\n"
              << "Класи патерну знаходяться в окремій бібліотеці NotificationLib (DLL)\n";

    for (int i = 1; i < argc; ++i)
        if (std::string(argv[i]) == "--no-delay") setDelaysEnabled(false);

    if (argc > 1 && std::string(argv[1]) == "demo") {
        runDemo();
        return 0;
    }

    while (true) {
        std::cout << "\nОберіть спосіб надсилання повідомлення:\n"
                  << "  1 - Електронний лист\n"
                  << "  2 - SMS\n"
                  << "  3 - Push-сповіщення\n"
                  << "  4 - Повідомлення в месенджері\n"
                  << "  5 - Відправити приклад усіма способами\n"
                  << "  0 - Вихід\n"
                  << "> " << std::flush;

        const auto line = readLine();
        if (!line || *line == "0") break;

        if (*line == "5") { runDemo(); continue; }

        const int choice = (line->size() == 1) ? (*line)[0] - '0' : -1;
        const auto sender = createSender(choice);
        if (!sender) {
            std::cout << "Немає такого пункту меню.\n";
            continue;
        }

        const ChannelInfo info = sender->channelInfo();
        bool eof = false;
        Message message = kDefaultMessage;
        const std::string recipient =
            ask("Отримувач (" + info.recipientHint + ")", info.recipientExample, eof);
        message.title = ask("Тема", kDefaultMessage.title, eof);
        message.text  = ask("Текст", kDefaultMessage.text, eof);

        notifyUser(*sender, message, recipient);
        if (eof) break;
    }

    std::cout << "До побачення!\n";
    return 0;
}
