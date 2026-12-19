#include "exceptions/InvalidDiscountException.h"

InvalidDiscountException::InvalidDiscountException(double percent)
    : MarketException("Некорректная величина скидки: " + std::to_string(percent) + "%")
{
}

// InvalidDiscountException — некорректная скидка; принимает процент (double).
