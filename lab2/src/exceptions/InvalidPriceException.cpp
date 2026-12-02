#include "exceptions/InvalidPriceException.h"

InvalidPriceException::InvalidPriceException(double price)
    : MarketException("Некорректная цена: " + std::to_string(price))
{
}

// InvalidPriceException — некорректная цена; принимает число (double).
