#include "FurnitureShop.h"

#include <iostream>

FurnitureShop::FurnitureShop(const Furniture::IFurnitureFactory& factory)
    : factory_(factory)
{
}

void FurnitureShop::assembleSet()
{
    // Клієнт не знає, які саме класи створюються, —
    // але гарантовано отримує сумісні між собою меблі.
    chair_ = factory_.createChair();
    sofa_  = factory_.createSofa();
    table_ = factory_.createCoffeeTable();
}

void FurnitureShop::showSet() const
{
    std::cout << "=== Комплект у стилі \"" << factory_.styleName() << "\" ===\n";

    std::cout << "  [Крісло] " << chair_->name()
              << " (ніжок: " << chair_->legs() << ")\n"
              << "           " << chair_->sitOn() << "\n";

    std::cout << "  [Диван]  " << sofa_->name()
              << " (місць: " << sofa_->seats() << ")\n"
              << "           " << sofa_->lieOn() << "\n";

    std::cout << "  [Столик] " << table_->name()
              << " (матеріал: " << table_->material() << ")\n"
              << "           " << table_->putCoffee() << "\n";

    std::cout << "  -> " << sofa_->placeNextTo(*chair_) << "\n\n";
}
