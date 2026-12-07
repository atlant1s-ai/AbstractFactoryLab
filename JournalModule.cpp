// Модуль «Журнал дій»: показує останні записи журналу, який веде Logger.

#include <iostream>

#include "DbManager.h"
#include "DocumentSaver.h"
#include "Logger.h"
#include "Modules.h"
#include "UiHelpers.h"

using namespace Lan;

static const char* kSrc = "Модуль Журнал";

SingletonAddresses journalModuleView()
{
    return { &DbManager::instance(), &Logger::instance(), &DocumentSaver::instance() };
}

void runJournalModule()
{
    Logger& log = Logger::instance();
    DocumentSaver& saver = DocumentSaver::instance();
    log.info(kSrc, "Користувач переглянув журнал дій");

    std::cout << "\n--- Журнал дій (останні 15 записів) ---\n";
    for (const std::string& line : log.lastLines(15))
        std::cout << "  " << line << '\n';
    std::cout << "Файл журналу: " << saver.rootPath() << "/" << log.logFileName() << '\n'
              << "Записів за цей сеанс: " << log.recordsThisSession() << '\n';
}
