// Єдине місце в програмі, де вирішується, яку конкретну фабрику створити.

#include "FurnitureLib/FurnitureFactory.h"

#include <stdexcept>

namespace Furniture {

std::unique_ptr<IFurnitureFactory> CreateFurnitureFactory(FurnitureStyle style) {
    switch (style) {
    case FurnitureStyle::Victorian: return std::make_unique<VictorianFurnitureFactory>();
    case FurnitureStyle::Modern:    return std::make_unique<ModernFurnitureFactory>();
    case FurnitureStyle::ArtDeco:   return std::make_unique<ArtDecoFurnitureFactory>();
    }
    throw std::invalid_argument("Невідомий стиль меблів");
}

} // namespace Furniture
