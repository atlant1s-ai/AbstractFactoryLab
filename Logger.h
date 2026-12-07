#pragma once

#include <cstddef>
#include <mutex>
#include <string>
#include <vector>

#include "Export.h"

namespace Lan {

class DocumentSaver;

enum class LogLevel { Info, Warning, Error };

// =====================================================================
//  ОДИНАК №3: Logger
//  Записує всі дії користувача та операції програми в журнал.
//  Сам у файл не пише — зберігає журнал через DocumentSaver
//  (тримає на нього посилання saver_).
// =====================================================================
class SINGLETON_API Logger {
public:
    static Logger& instance();
    static int instancesCreated();

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    void log(LogLevel level, const std::string& source, const std::string& message);
    void info(const std::string& source, const std::string& message);
    void warning(const std::string& source, const std::string& message);
    void error(const std::string& source, const std::string& message);

    std::vector<std::string> lastLines(std::size_t count) const;
    std::string logFileName() const;
    int recordsThisSession() const;

    // Об'єкт, через який Logger зберігає журнал (зв'язок Logger -> DocumentSaver).
    DocumentSaver& storage() const;

private:
    Logger();
    ~Logger();

    DocumentSaver& saver_;
    std::string fileName_;
    int records_ = 0;
    mutable std::mutex mutex_;
};

} // namespace Lan
