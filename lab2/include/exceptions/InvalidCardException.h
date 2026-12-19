#pragma once

#include "MarketException.h"

#include <string>

/**
 * @brief Некорректная банковская карта.
 */
class InvalidCardException : public MarketException {
public:
    explicit InvalidCardException(const std::string& cardNumber);
    ~InvalidCardException() override = default;
};
