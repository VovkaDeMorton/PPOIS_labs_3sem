#pragma once

#include "MarketException.h"

#include <string>

/**
 * @brief Некорректный штрихкод.
 */
class InvalidBarcodeException : public MarketException {
public:
    explicit InvalidBarcodeException(const std::string& barcode);
    ~InvalidBarcodeException() override = default;
};
