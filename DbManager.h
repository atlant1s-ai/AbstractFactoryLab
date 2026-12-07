#pragma once

#include <cstddef>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include "Computer.h"
#include "Export.h"

namespace Lan {

class Logger;

// =====================================================================
//  ОДИНАК №1: DbManager
//  Глобальна точка доступу до бази даних комп'ютерів локальної мережі.
//  Усі операції з базою логуються через Logger (посилання logger_).
// =====================================================================
class SINGLETON_API DbManager {
public:
    static DbManager& instance();
    static int instancesCreated();

    DbManager(const DbManager&) = delete;
    DbManager& operator=(const DbManager&) = delete;

    std::vector<Computer> all() const;
    std::optional<Computer> find(int id) const;
    std::vector<Computer> search(const std::string& text) const;

    // Повертає інвентарний номер нового запису або 0 (причина — в error).
    int add(const Computer& computer, std::string* error = nullptr);
    bool update(const Computer& computer, std::string* error = nullptr);
    bool remove(int id);

    std::size_t count() const;
    std::string databasePath() const;

    // Об'єкт, через який DbManager логує операції (зв'язок DbManager -> Logger).
    Logger& logger() const;

private:
    DbManager();
    ~DbManager();

    void load();
    void saveToFile() const;
    void seedDemoData();
    bool ipTaken(const std::string& ip, int exceptId) const;

    Logger& logger_;
    std::vector<Computer> computers_;
    int nextId_ = 1;
    std::string path_;
    mutable std::mutex mutex_;
};

} // namespace Lan
