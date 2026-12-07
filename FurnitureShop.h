#pragma once

#include <memory>

#include <FurnitureLib/FurnitureFactory.h>

// =====================================================================
//  КЛІЄНТ
//  Отримує фабрику ззовні і працює лише з абстрактними інтерфейсами.
//  Тут немає жодного згадування Victorian/Modern/ArtDeco — тому
//  додавання нового стилю не вимагає змін у цьому класі.
// =====================================================================

class FurnitureShop {
public:
    explicit FurnitureShop(const Furniture::IFurnitureFactory& factory);

    // Створює повний комплект меблів одного стилю.
    void assembleSet();

    // Демонструє, як продукти використовуються та взаємодіють.
    void showSet() const;

private:
    const Furniture::IFurnitureFactory& factory_;

    std::unique_ptr<Furniture::IChair>       chair_;
    std::unique_ptr<Furniture::ISofa>        sofa_;
    std::unique_ptr<Furniture::ICoffeeTable> table_;
};
