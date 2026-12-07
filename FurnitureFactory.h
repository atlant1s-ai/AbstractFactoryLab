#pragma once

#include <memory>
#include <string>

#include "Export.h"
#include "Products.h"

// =====================================================================
//  АБСТРАКТНА ФАБРИКА
//  Оголошує методи створення КОЖНОГО продукту сімейства.
//  Методи повертають абстрактні продукти (IChair, ISofa, ICoffeeTable).
// =====================================================================

namespace Furniture {

class IFurnitureFactory {
public:
    virtual ~IFurnitureFactory() = default;

    virtual std::unique_ptr<IChair>       createChair() const = 0;
    virtual std::unique_ptr<ISofa>        createSofa() const = 0;
    virtual std::unique_ptr<ICoffeeTable> createCoffeeTable() const = 0;

    virtual std::string styleName() const = 0;
};

// =====================================================================
//  КОНКРЕТНІ ФАБРИКИ
//  Кожна фабрика створює продукти лише ОДНОГО стилю (однієї варіації).
//  Класи експортуються з DLL (FURNITURE_API).
// =====================================================================

class FURNITURE_API VictorianFurnitureFactory : public IFurnitureFactory {
public:
    std::unique_ptr<IChair>       createChair() const override;
    std::unique_ptr<ISofa>        createSofa() const override;
    std::unique_ptr<ICoffeeTable> createCoffeeTable() const override;
    std::string styleName() const override;
};

class FURNITURE_API ModernFurnitureFactory : public IFurnitureFactory {
public:
    std::unique_ptr<IChair>       createChair() const override;
    std::unique_ptr<ISofa>        createSofa() const override;
    std::unique_ptr<ICoffeeTable> createCoffeeTable() const override;
    std::string styleName() const override;
};

class FURNITURE_API ArtDecoFurnitureFactory : public IFurnitureFactory {
public:
    std::unique_ptr<IChair>       createChair() const override;
    std::unique_ptr<ISofa>        createSofa() const override;
    std::unique_ptr<ICoffeeTable> createCoffeeTable() const override;
    std::string styleName() const override;
};

// =====================================================================
//  Допоміжна функція: обрати конкретну фабрику за налаштуванням.
//  Так клієнт може взагалі не згадувати конкретні класи фабрик.
// =====================================================================

enum class FurnitureStyle {
    Victorian,
    Modern,
    ArtDeco
};

FURNITURE_API std::unique_ptr<IFurnitureFactory> CreateFurnitureFactory(FurnitureStyle style);

} // namespace Furniture
