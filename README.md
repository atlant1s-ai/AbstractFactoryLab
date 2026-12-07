# Лабораторна робота: патерн «Одинак» (Singleton), C++, DLL

**Одинак** — породжувальний патерн, який гарантує, що клас має лише один
екземпляр, і надає глобальну точку доступу до нього.

**Індивідуальне завдання 24:** база даних комп'ютерів локальної мережі
(опис апаратного забезпечення: процесор, ОЗП, накопичувач, ОС, IP-адреса, розміщення).

Реалізовано всі три Одинаки:

| Клас            | Призначення | Кого використовує |
|-----------------|-------------|-------------------|
| `DbManager`     | глобальна точка доступу до бази даних комп'ютерів | `Logger& logger_` |
| `Logger`        | журнал усіх дій користувача та операцій з базою | `DocumentSaver& saver_` |
| `DocumentSaver` | глобальна точка доступу до репозиторію документів (папка `documents/`) | — |

```mermaid
classDiagram
    class DbManager {
        -Logger& logger_
        -DbManager()
        +instance()$ DbManager&
        +all() / find() / search()
        +add() / update() / remove()
    }
    class Logger {
        -DocumentSaver& saver_
        -Logger()
        +instance()$ Logger&
        +info() / warning() / error()
        +lastLines(n)
    }
    class DocumentSaver {
        -DocumentSaver()
        +instance()$ DocumentSaver&
        +save() / append() / read() / list()
    }
    DbManager --> Logger : логує операції
    Logger --> DocumentSaver : зберігає журнал
```

## Структура рішення

```
SingletonLab/
├── SingletonLab.sln                ← відкривати у Visual Studio 2022
├── SingletonLib/                   ← ПРОЄКТ DLL (класи-Одинаки)
│   ├── Export.h                    ← макрос SINGLETON_API (dllexport / dllimport)
│   ├── Computer.h                  ← запис бази: комп'ютер і його обладнання
│   ├── DbManager.h / .cpp          ← Одинак №1: база даних
│   ├── DocumentSaver.h / .cpp      ← Одинак №2: репозиторій документів
│   ├── Logger.h / .cpp             ← Одинак №3: журнал дій
│   ├── TimeUtils.h                 ← дата/час для журналу
│   └── dllmain.cpp
├── LanInventoryApp/                ← ЗАСТОСУНОК З КІЛЬКОХ МОДУЛІВ
│   ├── main.cpp                    ← головне меню
│   ├── InventoryModule.cpp         ← модуль «Комп'ютери мережі» (CRUD, пошук)
│   ├── ReportModule.cpp            ← модуль «Звіти» (статистика, звіт у документ)
│   ├── JournalModule.cpp           ← модуль «Журнал дій»
│   ├── SingletonCheck.cpp          ← перевірка: адреси екземплярів у всіх модулях
│   ├── Modules.h
│   └── UiHelpers.h / .cpp          ← ввід, таблиці, кирилиця в консолі
└── CMakeLists.txt                  ← альтернативна збірка
```

## Як реалізовано Одинака

```cpp
class SINGLETON_API Logger {
public:
    static Logger& instance();                    // глобальна точка доступу
    Logger(const Logger&) = delete;               // копіювати заборонено
    Logger& operator=(const Logger&) = delete;
private:
    Logger();                                     // створити ззовні неможливо
    ~Logger();
    DocumentSaver& saver_;                        // посилання на інший Одинак
};

// Logger.cpp (всередині DLL)
Logger& Logger::instance() {
    static Logger instance;   // створюється один раз, при першому виклику
    return instance;          // потокобезпечно з C++11 ("Singleton Мейєрса")
}

Logger::Logger() : saver_(DocumentSaver::instance()) { ... }
```

* Конструктор закритий, копіювання заборонене — інший екземпляр створити не можна.
* `instance()` **визначений у .cpp файлі DLL**, а не в заголовку. Якби він був
  inline у заголовку, то DLL і exe могли б мати кожен свою статичну змінну,
  тобто **два** «Одинаки». Так екземпляр один на весь процес.
* Зв'язки зроблені посиланнями, які заповнюються в конструкторі:
  `DbManager` → `Logger::instance()`, `Logger` → `DocumentSaver::instance()`.
  Тому при першому зверненні до `DbManager` по ланцюжку створюються всі три об'єкти.
* Статичні об'єкти знищуються у зворотному порядку, тому `Logger` у деструкторі
  ще може записати «Сеанс завершено» через `DocumentSaver`.
* `DocumentSaver` сам нічого не логує — інакше вийшов би цикл Logger ↔ DocumentSaver.

## Кілька модулів — один екземпляр

Кожен модуль (`InventoryModule.cpp`, `ReportModule.cpp`, `JournalModule.cpp`,
`main.cpp`) **сам** викликає `DbManager::instance()`, `Logger::instance()`,
`DocumentSaver::instance()`. Пункт меню **4 — «Перевірка»** виводить адреси
отриманих об'єктів з кожного модуля, а також адреси, на які посилаються
`DbManager::logger_` та `Logger::saver_`. Усі вони однакові, а лічильник
показує, що конструктор кожного класу викликався рівно 1 раз.

## Що зберігається на диску

Файли з'являються поруч з exe (`bin\x64\Debug\`):

* `lan_computers.db` — база даних комп'ютерів (при першому запуску заповнюється
  прикладами; зберігається після кожної зміни);
* `documents\journal.log` — журнал усіх дій користувача (пише Logger через DocumentSaver);
* `documents\report_*.txt` — звіти про обладнання (модуль «Звіти»).

## Запуск

1. Відкрити `SingletonLab.sln` у Visual Studio 2022.
2. `Ctrl+F5` — збереться `SingletonLib.dll`, потім `LanInventoryApp.exe`.

> Visual Studio 2019: при відкритті погодьтеся на *Retarget Projects*.
