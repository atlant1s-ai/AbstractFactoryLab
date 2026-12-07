// Модуль «Звіти»: статистика обладнання і збереження звітів через DocumentSaver.

#include <cstdio>
#include <iostream>
#include <map>
#include <sstream>

#include "DbManager.h"
#include "DocumentSaver.h"
#include "Logger.h"
#include "Modules.h"
#include "UiHelpers.h"

using namespace Lan;

static const char* kSrc = "Модуль Звіти";

SingletonAddresses reportModuleView()
{
    return { &DbManager::instance(), &Logger::instance(), &DocumentSaver::instance() };
}

static std::string statistics(const std::vector<Computer>& computers)
{
    int totalRam = 0, ssd = 0, hdd = 0;
    std::map<std::string, int> byOs, byRoom;
    for (const Computer& c : computers) {
        totalRam += c.ramGb;
        if (c.storage.find("SSD") != std::string::npos) ++ssd;
        else if (c.storage.find("HDD") != std::string::npos) ++hdd;
        ++byOs[c.os.empty() ? "(не вказано)" : c.os];
        ++byRoom[c.room.empty() ? "(не вказано)" : c.room];
    }
    char avg[32];
    std::snprintf(avg, sizeof(avg), "%.1f",
                  computers.empty() ? 0.0 : double(totalRam) / computers.size());

    std::ostringstream out;
    out << "Комп'ютерів у мережі: " << computers.size() << '\n'
        << "Оперативна пам'ять: усього " << totalRam << " ГБ, в середньому " << avg << " ГБ\n"
        << "Накопичувачі: SSD - " << ssd << ", HDD - " << hdd
        << ", інші - " << (computers.size() - ssd - hdd) << '\n'
        << "Операційні системи:\n";
    for (const auto& [os, n] : byOs)
        out << "  " << fit(os, 22) << n << '\n';
    out << "Приміщення:\n";
    for (const auto& [room, n] : byRoom)
        out << "  " << fit(room, 22) << n << '\n';
    return out.str();
}

static void saveReport(DbManager& db, DocumentSaver& saver, Logger& log)
{
    const auto computers = db.all();
    const std::string name = "report_" + nowString("%Y-%m-%d_%H-%M-%S") + ".txt";
    const std::string content =
        "ЗВІТ: апаратне забезпечення комп'ютерів локальної мережі\n"
        "Сформовано: " + nowString("%Y-%m-%d %H:%M:%S") + "\n\n" +
        computerTable(computers) + "\n" + statistics(computers);

    if (saver.save(name, content)) {
        std::cout << "Звіт збережено: " << saver.rootPath() << "/" << name
                  << " (" << content.size() << " байт)\n";
        log.info(kSrc, "Користувач зберіг звіт " + name);
    } else {
        std::cout << "Не вдалося зберегти звіт.\n";
        log.error(kSrc, "Помилка збереження звіту " + name);
    }
}

static void listDocuments(DocumentSaver& saver, Logger& log)
{
    log.info(kSrc, "Користувач переглянув список документів");
    std::cout << "\nРепозиторій документів: " << saver.rootPath() << '\n';
    for (const DocumentInfo& d : saver.list())
        std::cout << "  " << fit(d.name, 36) << fitRight(std::to_string(d.sizeBytes), 8) << " байт\n";
}

void runReportModule()
{
    DbManager& db = DbManager::instance();
    DocumentSaver& saver = DocumentSaver::instance();
    Logger& log = Logger::instance();
    log.info(kSrc, "Користувач відкрив модуль");

    while (!inputEnded()) {
        std::cout << "\n--- Модуль «Звіти» ---\n"
                  << "  1 - Статистика обладнання мережі\n"
                  << "  2 - Зберегти звіт у документ\n"
                  << "  3 - Документи в репозиторії\n"
                  << "  0 - Назад до головного меню\n";
        const std::string choice = input("> ");
        if (choice == "0" || inputEnded()) break;
        if (choice == "1") {
            log.info(kSrc, "Користувач переглянув статистику");
            std::cout << '\n' << statistics(db.all());
        }
        else if (choice == "2") saveReport(db, saver, log);
        else if (choice == "3") listDocuments(saver, log);
        else std::cout << "Немає такого пункту меню.\n";
    }
    log.info(kSrc, "Користувач закрив модуль");
}
