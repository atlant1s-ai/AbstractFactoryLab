# Лабораторна робота: патерн «Фабричний метод» (C++, DLL)

**Варіант 24.** Система формує повідомлення для користувачів у вигляді
електронного листа, SMS, push-сповіщення або повідомлення в месенджері.
Користувач обирає спосіб надсилання, а програма показує процес формування
та відправлення повідомлення.

**Фабричний метод** — породжувальний патерн, який визначає загальний
інтерфейс для створення об'єктів у суперкласі, дозволяючи підкласам
змінювати тип створюваних об'єктів.

## Структура рішення

```
FactoryMethodLab/
├── FactoryMethodLab.sln            ← відкривати у Visual Studio 2022
├── NotificationLib/                ← ПРОЄКТ DLL (класи патерну)
│   ├── Export.h                    ← макрос NOTIFY_API (dllexport / dllimport)
│   ├── Message.h                   ← Message, ChannelInfo, DeliveryReport
│   ├── Notification.h              ← ПРОДУКТ: інтерфейс INotification
│   ├── NotificationSender.h        ← ТВОРЕЦЬ + 4 конкретні творці
│   ├── NotificationSender.cpp      ← бізнес-логіка send()
│   ├── EmailNotification.cpp       ← лист + EmailSender::createNotification()
│   ├── SmsNotification.cpp         ← SMS + SmsSender::createNotification()
│   ├── PushNotification.cpp        ← push + PushSender::createNotification()
│   ├── MessengerNotification.cpp   ← месенджер + MessengerSender::createNotification()
│   ├── TextUtils.h                 ← допоміжні функції для UTF-8 тексту
│   └── dllmain.cpp                 ← точка входу DLL
├── NotificationApp/                ← КОНСОЛЬНИЙ ЗАСТОСУНОК (використовує DLL)
│   ├── main.cpp                    ← меню, вибір творця, показ процесу
│   └── ConsoleIO.h/.cpp            ← ввід/вивід кирилиці в консолі Windows
└── CMakeLists.txt                  ← альтернативна збірка
```

## Відповідність елементам патерну

| Роль у патерні     | Клас у проєкті |
|--------------------|----------------|
| Продукт            | `INotification` |
| Конкретні продукти | `EmailNotification`, `SmsNotification`, `PushNotification`, `MessengerNotification` |
| Творець            | `NotificationSender` (метод `send()` + фабричний метод `createNotification()`) |
| Конкретні творці   | `EmailSender`, `SmsSender`, `PushSender`, `MessengerSender` |
| Клієнт             | `main.cpp` (функція `notifyUser()` працює з базовим `NotificationSender`) |

```mermaid
classDiagram
    class INotification {
        <<interface>>
        +channelName()
        +validateRecipient(recipient)
        +format(message, recipient)
        +transmit(recipient, payload)
    }
    INotification <|.. EmailNotification
    INotification <|.. SmsNotification
    INotification <|.. PushNotification
    INotification <|.. MessengerNotification

    class NotificationSender {
        <<abstract>>
        +send(message, recipient) DeliveryReport
        #createNotification()* INotification
    }
    NotificationSender <|-- EmailSender
    NotificationSender <|-- SmsSender
    NotificationSender <|-- PushSender
    NotificationSender <|-- MessengerSender
    NotificationSender ..> INotification : створює
```

### Як це працює

`NotificationSender::send()` — однаковий для всіх каналів процес:

1. викликає **фабричний метод** `createNotification()`;
2. перевіряє отримувача (`validateRecipient`);
3. формує повідомлення (`format`);
4. відправляє його (`transmit`).

Базовий клас не знає, яке саме повідомлення створюється. Це вирішує
підклас-творець: `EmailSender` повертає `EmailNotification`, `SmsSender`
повертає `SmsNotification` і т. д. Кожен продукт формує і відправляє
повідомлення по-своєму:

* **Email** — заголовки From/To/Subject, вітання та підпис; імітація SMTP-сесії.
* **SMS** — короткий текст без форматування; рахує символи і кількість SMS
  (кирилиця кодується в UCS-2, тож в одну SMS влазить 70 символів).
* **Push** — JSON-пакет, текст обрізається до 100 символів.
* **Месенджер** — розмітка Markdown, відправка через Bot API.

Конкретні продукти оголошені в анонімному просторі імен усередині `.cpp`
файлів DLL — клієнт не може створити їх напряму. Щоб додати новий канал
(наприклад, Viber), достатньо дописати один `.cpp` з новим продуктом і
творцем; метод `send()` і клієнтський код `notifyUser()` не змінюються.

## Запуск (Visual Studio 2022)

1. Відкрити `FactoryMethodLab.sln`.
2. `Ctrl+F5` — спочатку збереться `NotificationLib.dll`, потім `NotificationApp.exe`
   (обидва в `bin\x64\Debug\`).
3. Обрати спосіб надсилання (1–4), ввести отримувача, тему й текст
   (або просто натискати Enter — підставляться приклади).
   Пункт **5** відправляє приклад усіма чотирма способами.

Якщо ввести неправильного отримувача (наприклад, номер без `+380`),
програма покаже, на якому кроці і чому відправлення не вдалось.

> Visual Studio 2019: при відкритті погодьтеся на *Retarget Projects*.
