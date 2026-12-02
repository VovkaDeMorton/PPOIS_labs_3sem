#pragma once

#include "MarketException.h"

#include <string>

/**
 * @brief Товар не найден в каталоге.
 */
class ProductNotFoundException : public MarketException {
public:
    explicit ProductNotFoundException(const std::string& barcode);
    ~ProductNotFoundException() override = default;
};
