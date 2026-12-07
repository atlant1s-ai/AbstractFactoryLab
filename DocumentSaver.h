#pragma once

#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

#include "Export.h"

namespace Lan {

struct DocumentInfo {
    std::string name;
    std::uintmax_t sizeBytes = 0;
};

// =====================================================================
//  ОДИНАК №2: DocumentSaver
//  Глобальна точка доступу до репозиторію документів (папка documents/).
//  Ним користуються Logger (журнал) та модуль звітів.
// =====================================================================
class SINGLETON_API DocumentSaver {
public:
    // Єдина точка доступу до екземпляра.
    static DocumentSaver& instance();
    // Скільки разів викликався конструктор (для перевірки: має бути 1).
    static int instancesCreated();

    // Копіювати та переміщувати Одинака заборонено.
    DocumentSaver(const DocumentSaver&) = delete;
    DocumentSaver& operator=(const DocumentSaver&) = delete;

    bool save(const std::string& name, const std::string& content);   // перезаписати
    bool append(const std::string& name, const std::string& text);    // дописати в кінець
    std::string read(const std::string& name) const;
    std::vector<DocumentInfo> list() const;
    std::string rootPath() const;

private:
    // Конструктор і деструктор закриті: створити об'єкт можна лише через instance().
    DocumentSaver();
    ~DocumentSaver();

    std::string root_;
    mutable std::mutex mutex_;
};

} // namespace Lan
