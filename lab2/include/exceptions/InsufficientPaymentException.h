#pragma once

#include "MarketException.h"

/**
 * @brief Недостаточно средств для оплаты.
 */
class InsufficientPaymentException : public MarketException {
public:
    InsufficientPaymentException(double required, double provided);
    ~InsufficientPaymentException() override = default;
};
