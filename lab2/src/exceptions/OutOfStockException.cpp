#include "exceptions/OutOfStockException.h"

OutOfStockException::OutOfStockException(const std::string& productName)
    : MarketException("Товар \"" + productName + "\" отсутствует в наличии")
{
}

// OutOfStockException — товара нет в наличии; принимает имя товара.
