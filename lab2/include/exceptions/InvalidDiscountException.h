#pragma once

#include "MarketException.h"

/**
 * @brief Некорректная величина скидки.
 */
class InvalidDiscountException : public MarketException {
public:
    explicit InvalidDiscountException(double percent);
    ~InvalidDiscountException() override = default;
};
