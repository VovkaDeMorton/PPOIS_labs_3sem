#pragma once

#include "MarketException.h"

/**
 * @brief Некорректная цена товара.
 */
class InvalidPriceException : public MarketException {
public:
    explicit InvalidPriceException(double price);
    ~InvalidPriceException() override = default;
};
