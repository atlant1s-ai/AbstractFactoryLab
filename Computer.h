#pragma once

#include <string>

namespace Lan {

// Запис бази даних: комп'ютер локальної мережі та його апаратне забезпечення.
struct Computer {
    int id = 0;               // інвентарний номер (видає база даних)
    std::string hostname;     // ім'я в мережі, напр. PC-LAB-01
    std::string ip;           // IP-адреса
    std::string room;         // де стоїть: кабінет / аудиторія
    std::string cpu;          // процесор
    int ramGb = 0;            // оперативна пам'ять, ГБ
    std::string storage;      // накопичувач, напр. SSD 512 GB
    std::string os;           // операційна система
};

} // namespace Lan
