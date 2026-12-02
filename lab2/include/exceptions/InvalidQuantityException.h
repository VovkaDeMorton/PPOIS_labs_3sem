#pragma once

#include "MarketException.h"

/**
 * @brief Некорректное количество товара.
 */
class InvalidQuantityException : public MarketException {
public:
    explicit InvalidQuantityException(int quantity);
    ~InvalidQuantityException() override = default;
};
