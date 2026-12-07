// Консольний застосунок, який використовує бібліотеку FurnitureLib.dll.
// Конфігурація (вибір стилю) відбувається тут, а вся решта коду
// працює з абстрактною фабрикою.

#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include <FurnitureLib/FurnitureFactory.h>

#include "FurnitureShop.h"

using Furniture::FurnitureStyle;

static void runWithStyle(FurnitureStyle style)
{
    // 1. Отримуємо конкретну фабрику з DLL (тип відомий лише тут).
    std::unique_ptr<Furniture::IFurnitureFactory> factory =
        Furniture::CreateFurnitureFactory(style);

    // 2. Передаємо її клієнту як абстрактну фабрику.
    FurnitureShop shop(*factory);
    shop.assembleSet();
    shop.showSet();
}

static void runAll()
{
    runWithStyle(FurnitureStyle::Victorian);
    runWithStyle(FurnitureStyle::Modern);
    runWithStyle(FurnitureStyle::ArtDeco);
}

static bool runChoice(int choice)
{
    switch (choice) {
    case 1: runWithStyle(FurnitureStyle::Victorian); return true;
    case 2: runWithStyle(FurnitureStyle::Modern);    return true;
    case 3: runWithStyle(FurnitureStyle::ArtDeco);   return true;
    case 4: runAll();                                return true;
    default: return false;
    }
}

int main(int argc, char* argv[])
{
#ifdef _WIN32
    // Щоб українські літери коректно відображались у консолі Windows.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "Лабораторна робота: патерн \"Абстрактна фабрика\"\n"
              << "Класи патерну знаходяться в окремій бібліотеці FurnitureLib (DLL)\n\n";

    // Неінтерактивний режим: ClientApp.exe 1|2|3|4
    if (argc > 1) {
        if (!runChoice(std::atoi(argv[1]))) {
            std::cout << "Невірний аргумент. Використання: ClientApp [1-4]\n";
            return 1;
        }
        return 0;
    }

    while (true) {
        std::cout << "Оберіть стиль меблів:\n"
                  << "  1 - Вікторіанський\n"
                  << "  2 - Модерн\n"
                  << "  3 - Ар-деко\n"
                  << "  4 - Показати всі\n"
                  << "  0 - Вихід\n"
                  << "> ";

        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Введіть число від 0 до 4.\n\n";
            continue;
        }

        if (choice == 0) break;

        std::cout << '\n';
        if (!runChoice(choice)) {
            std::cout << "Немає такого пункту меню.\n\n";
        }
    }

    std::cout << "До побачення!\n";
    return 0;
}
