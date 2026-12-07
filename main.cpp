// Облік комп'ютерів локальної мережі (індивідуальне завдання 24).
// Демонстрація патерну Одинак: DbManager, Logger, DocumentSaver знаходяться
// в бібліотеці SingletonLib.dll, а програма складається з кількох модулів,
// кожен з яких користується тими самими екземплярами.

#include <iostream>

#include "DbManager.h"
#include "DocumentSaver.h"
#include "Logger.h"
#include "Modules.h"
#include "UiHelpers.h"

using namespace Lan;

static const char* kSrc = "Головне меню";

int main()
{
    setupConsole();

    Logger& log = Logger::instance();
    log.info(kSrc, "Програму запущено");

    DbManager& db = DbManager::instance();
    std::cout << "=========== Облік комп'ютерів локальної мережі ===========\n"
              << "Патерн \"Одинак\": DbManager, Logger, DocumentSaver (SingletonLib.dll)\n"
              << "База даних: " << db.databasePath() << " (записів: " << db.count() << ")\n"
              << "Документи:  " << DocumentSaver::instance().rootPath() << '\n';

    while (!inputEnded()) {
        std::cout << "\nГоловне меню:\n"
                  << "  1 - Комп'ютери мережі (база даних)\n"
                  << "  2 - Звіти\n"
                  << "  3 - Журнал дій користувача\n"
                  << "  4 - Перевірка: єдиний екземпляр класів\n"
                  << "  0 - Вихід\n";
        const std::string choice = input("> ");
        if (choice == "0" || inputEnded()) break;

        log.info(kSrc, "Користувач обрав пункт " + choice);
        if      (choice == "1") runInventoryModule();
        else if (choice == "2") runReportModule();
        else if (choice == "3") runJournalModule();
        else if (choice == "4") runSingletonCheck();
        else {
            std::cout << "Немає такого пункту меню.\n";
            log.warning(kSrc, "Невідомий пункт меню: " + choice);
        }
    }

    log.info(kSrc, "Користувач завершив роботу програми");
    std::cout << "До побачення!\n";
    return 0;
}
