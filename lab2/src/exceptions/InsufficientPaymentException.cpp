#include "exceptions/InsufficientPaymentException.h"

InsufficientPaymentException::InsufficientPaymentException(double required, double provided)
    : MarketException("Недостаточно средств: требуется " + std::to_string(required) +
                      ", внесено " + std::to_string(provided))
{
}

// InsufficientPaymentException — не хватает средств; принимает требуемое и внесённое.
