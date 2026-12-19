#include "exceptions/ExpiredProductException.h"

ExpiredProductException::ExpiredProductException(const std::string& productName)
    : MarketException("У товара \"" + productName + "\" истёк срок годности")
{
}

// ExpiredProductException — истёк срок годности; принимает имя товара.
