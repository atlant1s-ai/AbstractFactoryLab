#include "Logger.h"

#include <atomic>
#include <sstream>

#include "DocumentSaver.h"
#include "TimeUtils.h"

namespace Lan {

static std::atomic<int> g_created{0};

Logger& Logger::instance()
{
    static Logger instance;
    return instance;
}

int Logger::instancesCreated() { return g_created.load(); }

Logger::Logger()
    : saver_(DocumentSaver::instance())   // Logger використовує DocumentSaver
    , fileName_("journal.log")
{
    ++g_created;
    saver_.append(fileName_, "\n========== Сеанс розпочато " + nowString() + " ==========\n");
}

Logger::~Logger()
{
    // DocumentSaver створено раніше за Logger, тому він ще існує:
    // статичні об'єкти знищуються у зворотному порядку.
    saver_.append(fileName_, "========== Сеанс завершено " + nowString() + " ==========\n");
}

void Logger::log(LogLevel level, const std::string& source, const std::string& message)
{
    const char* lvl = level == LogLevel::Info    ? "INFO "
                    : level == LogLevel::Warning ? "WARN "
                                                 : "ERROR";
    const std::string line = nowString() + " [" + lvl + "] [" + source + "] " + message + "\n";

    std::lock_guard<std::mutex> lock(mutex_);
    saver_.append(fileName_, line);
    ++records_;
}

void Logger::info(const std::string& s, const std::string& m)    { log(LogLevel::Info, s, m); }
void Logger::warning(const std::string& s, const std::string& m) { log(LogLevel::Warning, s, m); }
void Logger::error(const std::string& s, const std::string& m)   { log(LogLevel::Error, s, m); }

std::vector<std::string> Logger::lastLines(std::size_t count) const
{
    std::vector<std::string> lines;
    std::istringstream in(saver_.read(fileName_));
    std::string line;
    while (std::getline(in, line))
        if (!line.empty()) lines.push_back(line);
    if (lines.size() > count)
        lines.erase(lines.begin(), lines.end() - static_cast<std::ptrdiff_t>(count));
    return lines;
}

std::string Logger::logFileName() const { return fileName_; }

int Logger::recordsThisSession() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return records_;
}

DocumentSaver& Logger::storage() const { return saver_; }

} // namespace Lan
