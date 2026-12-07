// Сімейство "Вікторіанський стиль": конкретні продукти + конкретна фабрика.
// Класи продуктів у анонімному просторі імен — ззовні DLL їх не видно.

#include "FurnitureLib/FurnitureFactory.h"

namespace Furniture {
namespace {

class VictorianChair : public IChair {
public:
    std::string name() const override { return "Вікторіанське крісло"; }
    int legs() const override { return 4; }
    std::string sitOn() const override {
        return "Ви сідаєте на оксамитове крісло з різьбленою спинкою.";
    }
};

class VictorianSofa : public ISofa {
public:
    std::string name() const override { return "Вікторіанський диван"; }
    int seats() const override { return 3; }
    std::string lieOn() const override {
        return "Ви лягаєте на диван з візерунчастою обивкою та бахромою.";
    }
    std::string placeNextTo(const IChair& chair) const override {
        return name() + " гармонійно стоїть поруч із \"" + chair.name() + "\".";
    }
};

class VictorianCoffeeTable : public ICoffeeTable {
public:
    std::string name() const override { return "Вікторіанський столик"; }
    std::string material() const override { return "червоне дерево"; }
    std::string putCoffee() const override {
        return "Порцелянова чашка ставиться на мереживну серветку.";
    }
};

} // namespace

std::unique_ptr<IChair> VictorianFurnitureFactory::createChair() const {
    return std::make_unique<VictorianChair>();
}

std::unique_ptr<ISofa> VictorianFurnitureFactory::createSofa() const {
    return std::make_unique<VictorianSofa>();
}

std::unique_ptr<ICoffeeTable> VictorianFurnitureFactory::createCoffeeTable() const {
    return std::make_unique<VictorianCoffeeTable>();
}

std::string VictorianFurnitureFactory::styleName() const {
    return "Вікторіанський";
}

} // namespace Furniture
