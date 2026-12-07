// Модуль «Комп'ютери мережі»: перегляд, додавання, зміна, видалення, пошук.

#include <iostream>

#include "DbManager.h"
#include "DocumentSaver.h"
#include "Logger.h"
#include "Modules.h"
#include "UiHelpers.h"

using namespace Lan;

static const char* kSrc = "Модуль Комп'ютери";

SingletonAddresses inventoryModuleView()
{
    return { &DbManager::instance(), &Logger::instance(), &DocumentSaver::instance() };
}

static void showAll(DbManager& db, Logger& log)
{
    log.info(kSrc, "Користувач переглянув список комп'ютерів");
    const auto computers = db.all();
    std::cout << '\n' << computerTable(computers)
              << "Усього комп'ютерів: " << computers.size() << "\n";
}

static std::string inputIp(const std::string& prompt, const std::string& current = "")
{
    while (true) {
        std::string ip = current.empty() ? input(prompt) : inputDefault(prompt, current);
        if (inputEnded() || isValidIp(ip)) return ip;
        std::cout << "    Некоректна IP-адреса (приклад: 192.168.1.30).\n";
    }
}

static void addComputer(DbManager& db, Logger& log)
{
    log.info(kSrc, "Користувач почав додавання комп'ютера");
    std::cout << "\nНовий комп'ютер:\n";
    Computer c;
    do { c.hostname = input("  Ім'я хоста: "); } while (c.hostname.empty() && !inputEnded());
    c.ip      = inputIp("  IP-адреса: ");
    c.room    = input("  Розміщення (кабінет/аудиторія): ");
    c.cpu     = input("  Процесор: ");
    c.ramGb   = inputInt("  Оперативна пам'ять, ГБ: ", 1);
    c.storage = input("  Накопичувач: ");
    c.os      = input("  Операційна система: ");
    if (inputEnded()) return;

    std::string error;
    const int id = db.add(c, &error);
    if (id > 0) {
        std::cout << "Комп'ютер збережено в базі під інвентарним №" << id << ".\n";
    } else {
        std::cout << "Не збережено: " << error << "\n";
        log.warning(kSrc, "Користувачу відмовлено в додаванні: " + error);
    }
}

static void editComputer(DbManager& db, Logger& log)
{
    const int id = inputInt("\nІнвентарний номер комп'ютера: ", 1);
    auto found = db.find(id);
    if (!found) {
        std::cout << "Комп'ютер №" << id << " не знайдено.\n";
        log.warning(kSrc, "Користувач шукав для зміни неіснуючий комп'ютер #" + std::to_string(id));
        return;
    }
    log.info(kSrc, "Користувач редагує комп'ютер #" + std::to_string(id));
    std::cout << "Enter — залишити поточне значення.\n";
    Computer c = *found;
    c.hostname = inputDefault("  Ім'я хоста", c.hostname);
    c.ip       = inputIp("  IP-адреса", c.ip);
    c.room     = inputDefault("  Розміщення", c.room);
    c.cpu      = inputDefault("  Процесор", c.cpu);
    c.ramGb    = inputInt("  Оперативна пам'ять, ГБ [" + std::to_string(c.ramGb) + "]: ", 1, c.ramGb);
    c.storage  = inputDefault("  Накопичувач", c.storage);
    c.os       = inputDefault("  Операційна система", c.os);
    if (inputEnded()) return;

    std::string error;
    if (db.update(c, &error))
        std::cout << "Зміни збережено.\n";
    else
        std::cout << "Не збережено: " << error << "\n";
}

static void deleteComputer(DbManager& db, Logger& log)
{
    const int id = inputInt("\nІнвентарний номер комп'ютера: ", 1);
    auto found = db.find(id);
    if (!found) {
        std::cout << "Комп'ютер №" << id << " не знайдено.\n";
        return;
    }
    const std::string answer =
        input("Видалити " + found->hostname + " (" + found->ip + ")? (т/н): ");
    if (answer == "т" || answer == "Т" || answer == "y" || answer == "так") {
        db.remove(id);
        std::cout << "Комп'ютер видалено з бази.\n";
    } else {
        log.info(kSrc, "Користувач скасував видалення комп'ютера #" + std::to_string(id));
        std::cout << "Видалення скасовано.\n";
    }
}

static void searchComputers(DbManager& db, Logger& log)
{
    const std::string text = input("\nЩо шукати (хост, IP, процесор, ОС...): ");
    if (text.empty()) return;
    log.info(kSrc, "Користувач виконав пошук: \"" + text + "\"");
    const auto found = db.search(text);
    if (found.empty())
        std::cout << "Нічого не знайдено.\n";
    else
        std::cout << '\n' << computerTable(found) << "Знайдено: " << found.size() << "\n";
}

void runInventoryModule()
{
    // Модуль сам отримує Одинаків через їхні точки доступу.
    DbManager& db = DbManager::instance();
    Logger& log = Logger::instance();
    log.info(kSrc, "Користувач відкрив модуль");

    while (!inputEnded()) {
        std::cout << "\n--- Модуль «Комп'ютери мережі» ---\n"
                  << "  1 - Показати всі комп'ютери\n"
                  << "  2 - Додати комп'ютер\n"
                  << "  3 - Змінити дані комп'ютера\n"
                  << "  4 - Видалити комп'ютер\n"
                  << "  5 - Пошук\n"
                  << "  0 - Назад до головного меню\n";
        const std::string choice = input("> ");
        if (choice == "0" || inputEnded()) break;
        if      (choice == "1") showAll(db, log);
        else if (choice == "2") addComputer(db, log);
        else if (choice == "3") editComputer(db, log);
        else if (choice == "4") deleteComputer(db, log);
        else if (choice == "5") searchComputers(db, log);
        else std::cout << "Немає такого пункту меню.\n";
    }
    log.info(kSrc, "Користувач закрив модуль");
}
