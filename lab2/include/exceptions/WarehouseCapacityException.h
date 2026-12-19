#pragma once

#include "MarketException.h"

/**
 * @brief Превышена вместимость склада.
 */
class WarehouseCapacityException : public MarketException {
public:
    explicit WarehouseCapacityException(int capacity);
    ~WarehouseCapacityException() override = default;
};
