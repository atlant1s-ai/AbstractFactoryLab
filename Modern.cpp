// Сімейство "Модерн": конкретні продукти + конкретна фабрика.

#include "FurnitureLib/FurnitureFactory.h"

namespace Furniture {
namespace {

class ModernChair : public IChair {
public:
    std::string name() const override { return "Крісло модерн"; }
    int legs() const override { return 1; }
    std::string sitOn() const override {
        return "Ви сідаєте на мінімалістичне крісло на одній хромованій ніжці.";
    }
};

class ModernSofa : public ISofa {
public:
    std::string name() const override { return "Диван модерн"; }
    int seats() const override { return 2; }
    std::string lieOn() const override {
        return "Ви лягаєте на модульний диван з сірою тканиною.";
    }
    std::string placeNextTo(const IChair& chair) const override {
        return name() + " утворює стриманий комплект із \"" + chair.name() + "\".";
    }
};

class ModernCoffeeTable : public ICoffeeTable {
public:
    std::string name() const override { return "Столик модерн"; }
    std::string material() const override { return "загартоване скло"; }
    std::string putCoffee() const override {
        return "Чашка еспресо стоїть на скляній стільниці.";
    }
};

} // namespace

std::unique_ptr<IChair> ModernFurnitureFactory::createChair() const {
    return std::make_unique<ModernChair>();
}

std::unique_ptr<ISofa> ModernFurnitureFactory::createSofa() const {
    return std::make_unique<ModernSofa>();
}

std::unique_ptr<ICoffeeTable> ModernFurnitureFactory::createCoffeeTable() const {
    return std::make_unique<ModernCoffeeTable>();
}

std::string ModernFurnitureFactory::styleName() const {
    return "Модерн";
}

} // namespace Furniture
