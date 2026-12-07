#pragma once

// Модулі програми. Кожен модуль — окремий .cpp файл, який САМ звертається
// до DbManager::instance(), Logger::instance() і DocumentSaver::instance().
// Функції *View() повертають адреси об'єктів, отриманих у цьому модулі, —
// для перевірки, що всі модулі працюють з одними й тими самими екземплярами.

struct SingletonAddresses {
    const void* db;
    const void* logger;
    const void* saver;
};

void runInventoryModule();          // InventoryModule.cpp — робота з базою комп'ютерів
SingletonAddresses inventoryModuleView();

void runReportModule();             // ReportModule.cpp — статистика і звіти в документи
SingletonAddresses reportModuleView();

void runJournalModule();            // JournalModule.cpp — перегляд журналу дій
SingletonAddresses journalModuleView();

void runSingletonCheck();           // SingletonCheck.cpp — порівняння адрес
