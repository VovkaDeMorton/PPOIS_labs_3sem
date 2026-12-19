#include "exceptions/InvalidCardException.h"

InvalidCardException::InvalidCardException(const std::string& cardNumber)
    : MarketException("Некорректная банковская карта: " + cardNumber)
{
}

// InvalidCardException — некорректная банковская карта; принимает номер карты.
