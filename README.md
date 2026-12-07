# Лабораторна робота: патерн «Абстрактна фабрика» (C++, DLL)

**Абстрактна фабрика** — породжувальний патерн, який дає змогу створювати
сімейства пов'язаних об'єктів, не прив'язуючись до конкретних класів
створюваних об'єктів.

Приклад взято з книги «Занурення в патерни проектування»: магазин меблів.
Є **сімейство продуктів** (Крісло, Диван, Журнальний столик) і кілька
**варіацій** цього сімейства (Вікторіанський стиль, Модерн, Ар-деко).
Клієнт має отримувати меблі одного стилю і не знати, які саме класи створюються.

## Структура рішення

Усі файли лежать в одній папці, але це **два окремі проєкти** Visual Studio:
бібліотека DLL і консольний застосунок.

| Проєкт | Файли |
|--------|-------|
| `AbstractFactoryLab.sln` | рішення, яке об'єднує обидва проєкти — відкривати у Visual Studio 2022 |
| **FurnitureLib** (DLL, класи патерну) — `FurnitureLib.vcxproj` | `Export.h` — макрос FURNITURE_API (dllexport / dllimport)<br>`Products.h` — абстрактні продукти IChair, ISofa, ICoffeeTable<br>`FurnitureFactory.h` — абстрактна фабрика + 3 конкретні фабрики<br>`Victorian.cpp`, `Modern.cpp`, `ArtDeco.cpp` — продукти і фабрика кожного стилю<br>`FactoryProvider.cpp` — CreateFurnitureFactory(style)<br>`dllmain.cpp` — точка входу DLL |
| **ClientApp** (консоль, використовує DLL) — `ClientApp.vcxproj` | `FurnitureShop.h/.cpp` — клієнт, працює лише з інтерфейсами<br>`main.cpp` — вибір стилю і запуск |
| — | `CMakeLists.txt` — альтернативна збірка |

## Відповідність елементам патерну

| Роль у патерні          | Клас у проєкті |
|-------------------------|----------------|
| Абстрактні продукти     | `IChair`, `ISofa`, `ICoffeeTable` |
| Конкретні продукти      | `VictorianChair`, `ModernSofa`, `ArtDecoCoffeeTable` … (9 класів) |
| Абстрактна фабрика      | `IFurnitureFactory` |
| Конкретні фабрики       | `VictorianFurnitureFactory`, `ModernFurnitureFactory`, `ArtDecoFurnitureFactory` |
| Клієнт                  | `FurnitureShop` |

```mermaid
classDiagram
    class IFurnitureFactory {
        <<interface>>
        +createChair() IChair
        +createSofa() ISofa
        +createCoffeeTable() ICoffeeTable
    }
    class VictorianFurnitureFactory
    class ModernFurnitureFactory
    class ArtDecoFurnitureFactory
    IFurnitureFactory <|.. VictorianFurnitureFactory
    IFurnitureFactory <|.. ModernFurnitureFactory
    IFurnitureFactory <|.. ArtDecoFurnitureFactory

    class IChair { <<interface>> }
    class ISofa { <<interface>> }
    class ICoffeeTable { <<interface>> }
    IChair <|.. VictorianChair
    IChair <|.. ModernChair
    IChair <|.. ArtDecoChair
    ISofa <|.. VictorianSofa
    ISofa <|.. ModernSofa
    ISofa <|.. ArtDecoSofa
    ICoffeeTable <|.. VictorianCoffeeTable
    ICoffeeTable <|.. ModernCoffeeTable
    ICoffeeTable <|.. ArtDecoCoffeeTable

    class FurnitureShop {
        -factory : IFurnitureFactory
        +assembleSet()
        +showSet()
    }
    FurnitureShop --> IFurnitureFactory
```

Важливі моменти:

* Конкретні продукти оголошені в **анонімному просторі імен** усередині `.cpp`
  файлів DLL — клієнт фізично не може їх створити напряму, лише через фабрику.
* `FurnitureShop` не містить жодної згадки про конкретні стилі. Щоб додати
  новий стиль (наприклад, «Скандинавський»), достатньо дописати новий `.cpp`
  у DLL з трьома продуктами та фабрикою — код клієнта не змінюється.
* Фабрика гарантує сумісність продуктів: `ISofa::placeNextTo(const IChair&)`
  завжди отримує крісло того самого стилю.

## Як запустити (Visual Studio 2022)

1. Відкрити `AbstractFactoryLab.sln`.
2. Переконатися, що **ClientApp** — запускаємий проєкт
   (ПКМ → *Set as Startup Project*; зазвичай уже вибрано).
3. `Ctrl+F5`. Visual Studio спочатку збере `FurnitureLib.dll`, потім `ClientApp.exe`.

Обидва файли потрапляють у одну папку `bin\x64\Debug\` (або `Release`),
тому exe знаходить DLL без додаткових налаштувань.

> Якщо у вас Visual Studio 2019, при відкритті погодьтеся на
> *Retarget Projects* (або змініть Platform Toolset на v142 у властивостях).

Можна також запускати з аргументом: `ClientApp.exe 4` — одразу показати всі стилі.

## Як така DLL створюється «з нуля» (для звіту)

Аналог кроків зі статті metanit для C#, але для C++:

1. *File → New → Project* → шаблон **Dynamic-Link Library (DLL)** (C++) →
   назва `FurnitureLib`. Це аналог «Class Library» у C#.
2. Додати заголовки та `.cpp` з класами патерну. Класи, які мають бути
   доступні ззовні, позначити макросом `FURNITURE_API`
   (`__declspec(dllexport)` при збірці DLL — визначено `FURNITURELIB_EXPORTS`
   у *Properties → C/C++ → Preprocessor*).
3. У рішення додати проєкт **Console App** (`ClientApp`).
4. У `ClientApp`: ПКМ → *Add → Reference…* → поставити галочку на `FurnitureLib`
   (аналог «Add Reference» у C#; VS автоматично підключить `FurnitureLib.lib`).
5. Якщо проєкти лежать у різних папках: у `ClientApp` → *Properties → C/C++ →
   Additional Include Directories* додати папку з заголовками бібліотеки
   (тут обидва проєкти в одній папці, тому це не потрібно).
6. `#include "FurnitureFactory.h"` і користуватися фабриками.

Різниця з C#: у C++ DLL разом із нею створюється **import library** (`.lib`),
з якою лінкується exe, а заголовки (`.h`) відіграють роль опису інтерфейсу
бібліотеки (у C# цю інформацію містять метадані самої збірки).

## Збірка через CMake (не обов'язково)

```bash
cmake -S . -B build
cmake --build build
./build/bin/ClientApp
```
