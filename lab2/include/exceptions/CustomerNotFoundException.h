#pragma once

#include "MarketException.h"

#include <string>

/**
 * @brief Покупатель не найден.
 */
class CustomerNotFoundException : public MarketException {
public:
    explicit CustomerNotFoundException(const std::string& customerId);
    ~CustomerNotFoundException() override = default;
};
