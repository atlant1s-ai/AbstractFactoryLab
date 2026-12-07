#include "DocumentSaver.h"

#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace Lan {

static std::atomic<int> g_created{0};

DocumentSaver& DocumentSaver::instance()
{
    // "Singleton Мейєрса": статична локальна змінна створюється один раз,
    // при першому виклику, і це потокобезпечно (C++11).
    // Функція визначена в .cpp файлі DLL, тому екземпляр один на весь
    // процес — і для DLL, і для exe.
    static DocumentSaver instance;
    return instance;
}

int DocumentSaver::instancesCreated() { return g_created.load(); }

DocumentSaver::DocumentSaver()
    : root_("documents")
{
    ++g_created;
    std::error_code ec;
    fs::create_directories(root_, ec);
}

DocumentSaver::~DocumentSaver() = default;

bool DocumentSaver::save(const std::string& name, const std::string& content)
{
    std::lock_guard<std::mutex> lock(mutex_);
    std::ofstream out(fs::path(root_) / name, std::ios::binary | std::ios::trunc);
    out << content;
    return static_cast<bool>(out);
}

bool DocumentSaver::append(const std::string& name, const std::string& text)
{
    std::lock_guard<std::mutex> lock(mutex_);
    std::ofstream out(fs::path(root_) / name, std::ios::binary | std::ios::app);
    out << text;
    return static_cast<bool>(out);
}

std::string DocumentSaver::read(const std::string& name) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    std::ifstream in(fs::path(root_) / name, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

std::vector<DocumentInfo> DocumentSaver::list() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<DocumentInfo> docs;
    std::error_code ec;
    for (const auto& entry : fs::directory_iterator(root_, ec)) {
        if (entry.is_regular_file())
            docs.push_back({ entry.path().filename().u8string(), entry.file_size() });
    }
    std::sort(docs.begin(), docs.end(),
              [](const DocumentInfo& a, const DocumentInfo& b) { return a.name < b.name; });
    return docs;
}

std::string DocumentSaver::rootPath() const
{
    std::error_code ec;
    return fs::absolute(root_, ec).u8string();
}

} // namespace Lan
