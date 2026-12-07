#include "DbManager.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "Logger.h"

namespace Lan {

static std::atomic<int> g_created{0};
static const char* kSource = "DbManager";

namespace {

std::string clean(std::string s)
{
    // ';' — роздільник полів у файлі бази, переводи рядків — роздільник записів.
    for (char& c : s)
        if (c == ';' || c == '\n' || c == '\r') c = ',';
    return s;
}

std::string lower(std::string s)
{
    for (char& c : s)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string describe(const Computer& c)
{
    return "#" + std::to_string(c.id) + " " + c.hostname + " (" + c.ip + ")";
}

} // namespace

DbManager& DbManager::instance()
{
    static DbManager instance;
    return instance;
}

int DbManager::instancesCreated() { return g_created.load(); }

DbManager::DbManager()
    : logger_(Logger::instance())   // DbManager використовує Logger
    , path_("lan_computers.db")
{
    ++g_created;
    load();
}

DbManager::~DbManager()
{
    logger_.info(kSource, "З'єднання з базою даних закрито");
}

void DbManager::load()
{
    std::ifstream in(path_, std::ios::binary);
    if (!in) {
        logger_.warning(kSource, "Файл бази " + path_ + " не знайдено — створюю нову базу");
        seedDemoData();
        saveToFile();
        return;
    }

    std::string line;
    std::getline(in, line);   // заголовок
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        std::vector<std::string> f;
        std::stringstream ss(line);
        std::string part;
        while (std::getline(ss, part, ';')) f.push_back(part);
        if (f.size() < 8) continue;
        Computer c;
        c.id = std::atoi(f[0].c_str());
        c.hostname = f[1]; c.ip = f[2]; c.room = f[3]; c.cpu = f[4];
        c.ramGb = std::atoi(f[5].c_str());
        c.storage = f[6]; c.os = f[7];
        computers_.push_back(c);
        nextId_ = std::max(nextId_, c.id + 1);
    }
    logger_.info(kSource, "Підключено до бази " + path_ + ", записів: " +
                          std::to_string(computers_.size()));
}

void DbManager::saveToFile() const
{
    std::ofstream out(path_, std::ios::binary | std::ios::trunc);
    out << "id;hostname;ip;room;cpu;ram_gb;storage;os\n";
    for (const Computer& c : computers_)
        out << c.id << ';' << c.hostname << ';' << c.ip << ';' << c.room << ';' << c.cpu
            << ';' << c.ramGb << ';' << c.storage << ';' << c.os << '\n';
}

void DbManager::seedDemoData()
{
    const Computer demo[] = {
        {0, "SRV-FILE-01", "192.168.1.2",  "серверна",  "Intel Xeon E-2236",   32, "RAID1 2x2 TB",  "Windows Server 2022"},
        {0, "PC-ADM-01",   "192.168.1.10", "каб. 101",  "Intel Core i5-12400", 16, "SSD 512 GB",    "Windows 11 Pro"},
        {0, "PC-ACC-02",   "192.168.1.15", "каб. 108",  "AMD Ryzen 3 4300G",    8, "SSD 256 GB",    "Windows 11 Pro"},
        {0, "PC-LAB-01",   "192.168.1.21", "ауд. 305",  "Intel Core i3-10100",  8, "HDD 1 TB",      "Windows 10 Pro"},
        {0, "PC-LAB-02",   "192.168.1.22", "ауд. 305",  "Intel Core i3-10100",  8, "SSD 256 GB",    "Windows 10 Pro"},
        {0, "PC-LAB-03",   "192.168.1.23", "ауд. 305",  "AMD Ryzen 5 5600G",   16, "SSD 512 GB",    "Ubuntu 22.04"},
    };
    for (Computer c : demo) {
        c.id = nextId_++;
        computers_.push_back(c);
    }
    logger_.info(kSource, "Створено базу з демонстраційними даними, записів: " +
                          std::to_string(computers_.size()));
}

bool DbManager::ipTaken(const std::string& ip, int exceptId) const
{
    return std::any_of(computers_.begin(), computers_.end(),
                       [&](const Computer& c) { return c.ip == ip && c.id != exceptId; });
}

std::vector<Computer> DbManager::all() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return computers_;
}

std::optional<Computer> DbManager::find(int id) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    for (const Computer& c : computers_)
        if (c.id == id) return c;
    return std::nullopt;
}

std::vector<Computer> DbManager::search(const std::string& text) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    const std::string needle = lower(text);
    std::vector<Computer> found;
    for (const Computer& c : computers_) {
        const std::string hay = lower(c.hostname + ' ' + c.ip + ' ' + c.room + ' ' +
                                      c.cpu + ' ' + c.storage + ' ' + c.os);
        if (hay.find(needle) != std::string::npos) found.push_back(c);
    }
    logger_.info(kSource, "Пошук \"" + text + "\": знайдено " + std::to_string(found.size()));
    return found;
}

int DbManager::add(const Computer& computer, std::string* error)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (ipTaken(computer.ip, 0)) {
        if (error) *error = "IP-адреса " + computer.ip + " вже зайнята іншим комп'ютером";
        logger_.warning(kSource, "Відхилено додавання " + computer.hostname +
                                 ": IP " + computer.ip + " вже зайнята");
        return 0;
    }
    Computer c = computer;
    c.id = nextId_++;
    c.hostname = clean(c.hostname); c.ip = clean(c.ip); c.room = clean(c.room);
    c.cpu = clean(c.cpu); c.storage = clean(c.storage); c.os = clean(c.os);
    computers_.push_back(c);
    saveToFile();
    logger_.info(kSource, "INSERT: додано комп'ютер " + describe(c));
    return c.id;
}

bool DbManager::update(const Computer& computer, std::string* error)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = std::find_if(computers_.begin(), computers_.end(),
                           [&](const Computer& c) { return c.id == computer.id; });
    if (it == computers_.end()) {
        if (error) *error = "Комп'ютер #" + std::to_string(computer.id) + " не знайдено";
        return false;
    }
    if (ipTaken(computer.ip, computer.id)) {
        if (error) *error = "IP-адреса " + computer.ip + " вже зайнята іншим комп'ютером";
        logger_.warning(kSource, "Відхилено зміну " + describe(*it) + ": IP вже зайнята");
        return false;
    }
    Computer c = computer;
    c.hostname = clean(c.hostname); c.ip = clean(c.ip); c.room = clean(c.room);
    c.cpu = clean(c.cpu); c.storage = clean(c.storage); c.os = clean(c.os);
    *it = c;
    saveToFile();
    logger_.info(kSource, "UPDATE: змінено комп'ютер " + describe(c));
    return true;
}

bool DbManager::remove(int id)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = std::find_if(computers_.begin(), computers_.end(),
                           [&](const Computer& c) { return c.id == id; });
    if (it == computers_.end()) {
        logger_.warning(kSource, "DELETE: комп'ютер #" + std::to_string(id) + " не знайдено");
        return false;
    }
    const std::string what = describe(*it);
    computers_.erase(it);
    saveToFile();
    logger_.info(kSource, "DELETE: видалено комп'ютер " + what);
    return true;
}

std::size_t DbManager::count() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return computers_.size();
}

std::string DbManager::databasePath() const
{
    std::error_code ec;
    return std::filesystem::absolute(path_, ec).u8string();
}

Logger& DbManager::logger() const { return logger_; }

} // namespace Lan
