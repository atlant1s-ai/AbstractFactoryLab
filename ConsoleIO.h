#pragma once

#include <optional>
#include <string>

// Налаштування консолі на UTF-8 (щоб працювала кирилиця в Windows).
void setupConsole();

// Зчитати рядок з клавіатури в UTF-8. std::nullopt — кінець вводу.
std::optional<std::string> readLine();

// Затримка для наочної демонстрації кроків (можна вимкнути).
void delayMs(int milliseconds);
void setDelaysEnabled(bool enabled);
