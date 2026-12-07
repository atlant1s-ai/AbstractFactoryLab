#pragma once

// Допоміжні функції консольного інтерфейсу (ввід, таблиці, форматування).

#include <cstddef>
#include <string>
#include <vector>

#include "Computer.h"

void setupConsole();

// Ввід рядка з підказкою. Після кінця вводу (EOF) повертає "" і inputEnded() == true.
std::string input(const std::string& prompt);
bool inputEnded();

// Ввід з поточним значенням: Enter залишає його без змін.
std::string inputDefault(const std::string& prompt, const std::string& current);

// Ввід цілого числа >= minValue (повторює запит, доки не буде правильним).
// defaultValue >= 0 — значення, яке береться при порожньому вводі.
int inputInt(const std::string& prompt, int minValue, int defaultValue = -1);

bool isValidIp(const std::string& ip);

// Вирівнювання з урахуванням кирилиці (рахуються символи, а не байти).
std::string fit(const std::string& text, std::size_t width);
std::string fitRight(const std::string& text, std::size_t width);

std::string computerTable(const std::vector<Lan::Computer>& computers);
std::string addressOf(const void* p);
std::string nowString(const char* format);
