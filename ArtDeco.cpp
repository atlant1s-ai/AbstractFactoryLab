// Сімейство "Ар-деко": конкретні продукти + конкретна фабрика.

#include "FurnitureLib/FurnitureFactory.h"

namespace Furniture {
namespace {

class ArtDecoChair : public IChair {
public:
    std::string name() const override { return "Крісло ар-деко"; }
    int legs() const override { return 4; }
    std::string sitOn() const override {
        return "Ви сідаєте на крісло з геометричною спинкою та золотим кантом.";
    }
};

class ArtDecoSofa : public ISofa {
public:
    std::string name() const override { return "Диван ар-деко"; }
    int seats() const override { return 3; }
    std::string lieOn() const override {
        return "Ви лягаєте на шкіряний диван з обтічними формами.";
    }
    std::string placeNextTo(const IChair& chair) const override {
        return name() + " разом із \"" + chair.name() + "\" створює інтер'єр 1920-х.";
    }
};

class ArtDecoCoffeeTable : public ICoffeeTable {
public:
    std::string name() const override { return "Столик ар-деко"; }
    std::string material() const override { return "мармур і латунь"; }
    std::string putCoffee() const override {
        return "Кава подається в чашці з геометричним орнаментом на мармурі.";
    }
};

} // namespace

std::unique_ptr<IChair> ArtDecoFurnitureFactory::createChair() const {
    return std::make_unique<ArtDecoChair>();
}

std::unique_ptr<ISofa> ArtDecoFurnitureFactory::createSofa() const {
    return std::make_unique<ArtDecoSofa>();
}

std::unique_ptr<ICoffeeTable> ArtDecoFurnitureFactory::createCoffeeTable() const {
    return std::make_unique<ArtDecoCoffeeTable>();
}

std::string ArtDecoFurnitureFactory::styleName() const {
    return "Ар-деко";
}

} // namespace Furniture
