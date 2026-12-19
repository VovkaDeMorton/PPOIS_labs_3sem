#pragma once

#include "MarketException.h"

#include <string>

/**
 * @brief У товара истёк срок годности.
 */
class ExpiredProductException : public MarketException {
public:
    explicit ExpiredProductException(const std::string& productName);
    ~ExpiredProductException() override = default;
};
