#pragma once

#include "MarketException.h"

#include <string>

/**
 * @brief Товара нет в наличии на складе.
 */
class OutOfStockException : public MarketException {
public:
    explicit OutOfStockException(const std::string& productName);
    ~OutOfStockException() override = default;
};
