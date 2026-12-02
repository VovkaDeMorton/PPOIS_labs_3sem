#include "exceptions/InvalidQuantityException.h"

InvalidQuantityException::InvalidQuantityException(int quantity)
    : MarketException("Некорректное количество товара: " + std::to_string(quantity))
{
}

// InvalidQuantityException — некорректное количество; принимает число (int).
