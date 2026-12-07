// Перевірка: всі модулі програми отримують ОДНІ Й ТІ САМІ об'єкти.

#include <iostream>
#include <string>
#include <vector>

#include "DbManager.h"
#include "DocumentSaver.h"
#include "Logger.h"
#include "Modules.h"
#include "UiHelpers.h"

using namespace Lan;

void runSingletonCheck()
{
    Logger::instance().info("Перевірка Одинака", "Користувач запустив перевірку екземплярів");

    struct Row { std::string from; SingletonAddresses a; };
    const std::vector<Row> rows = {
        { "Модуль «Комп'ютери»", inventoryModuleView() },
        { "Модуль «Звіти»",      reportModuleView() },
        { "Модуль «Журнал»",     journalModuleView() },
        { "Головне меню",        { &DbManager::instance(), &Logger::instance(),
                                   &DocumentSaver::instance() } },
    };

    // Посилання, які тримають самі Одинаки один на одного.
    const void* dbLogger = &DbManager::instance().logger();
    const void* loggerSaver = &Logger::instance().storage();

    std::cout << "\n--- Перевірка патерну Одинак ---\n"
              << "Кожен модуль сам викликає X::instance(). Адреси отриманих об'єктів:\n\n"
              << fit("Звідки отримано", 24) << " | " << fit("DbManager", 16) << " | "
              << fit("Logger", 16) << " | DocumentSaver\n"
              << "-------------------------+------------------+------------------+----------------\n";
    for (const Row& r : rows)
        std::cout << fit(r.from, 24) << " | " << fit(addressOf(r.a.db), 16) << " | "
                  << fit(addressOf(r.a.logger), 16) << " | " << addressOf(r.a.saver) << '\n';
    std::cout << fit("DbManager -> logger_", 24) << " | " << fit("-", 16) << " | "
              << fit(addressOf(dbLogger), 16) << " | -\n"
              << fit("Logger -> saver_", 24) << " | " << fit("-", 16) << " | "
              << fit("-", 16) << " | " << addressOf(loggerSaver) << "\n\n";

    bool same = dbLogger == rows[0].a.logger && loggerSaver == rows[0].a.saver;
    for (const Row& r : rows)
        same = same && r.a.db == rows[0].a.db && r.a.logger == rows[0].a.logger &&
               r.a.saver == rows[0].a.saver;

    std::cout << "Створено екземплярів: DbManager - " << DbManager::instancesCreated()
              << ", Logger - " << Logger::instancesCreated()
              << ", DocumentSaver - " << DocumentSaver::instancesCreated() << '\n';
    if (same)
        std::cout << "Результат: адреси збігаються — у всій програмі по одному екземпляру кожного класу.\n";
    else
        std::cout << "Результат: адреси НЕ збігаються!\n";
}
