#include "exceptions/WarehouseCapacityException.h"

WarehouseCapacityException::WarehouseCapacityException(int capacity)
    : MarketException("Превышена вместимость склада: " + std::to_string(capacity))
{
}

// WarehouseCapacityException — превышена вместимость склада; принимает вместимость.
