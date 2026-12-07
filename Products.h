#pragma once

#include <string>

// =====================================================================
//  АБСТРАКТНІ ПРОДУКТИ
//  Спільні інтерфейси для всіх варіацій кожного продукту сімейства.
//  Клієнт працює ТІЛЬКИ з цими інтерфейсами і не знає про конкретні
//  класи (VictorianChair, ModernSofa тощо) — вони сховані всередині DLL.
// =====================================================================

namespace Furniture {

// Абстрактний продукт A — Крісло
class IChair {
public:
    virtual ~IChair() = default;

    virtual std::string name() const = 0;
    virtual int legs() const = 0;
    virtual std::string sitOn() const = 0;
};

// Абстрактний продукт B — Диван
class ISofa {
public:
    virtual ~ISofa() = default;

    virtual std::string name() const = 0;
    virtual int seats() const = 0;
    virtual std::string lieOn() const = 0;

    // Продукти одного сімейства можуть взаємодіяти між собою.
    // Фабрика гарантує, що диван отримає крісло СВОГО стилю.
    virtual std::string placeNextTo(const IChair& chair) const = 0;
};

// Абстрактний продукт C — Журнальний столик
class ICoffeeTable {
public:
    virtual ~ICoffeeTable() = default;

    virtual std::string name() const = 0;
    virtual std::string material() const = 0;
    virtual std::string putCoffee() const = 0;
};

} // namespace Furniture
