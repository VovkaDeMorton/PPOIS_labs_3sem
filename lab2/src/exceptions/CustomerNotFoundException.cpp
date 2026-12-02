#include "exceptions/CustomerNotFoundException.h"

CustomerNotFoundException::CustomerNotFoundException(const std::string& customerId)
    : MarketException("Покупатель с идентификатором " + customerId + " не найден")
{
}

// CustomerNotFoundException — покупатель не найден; принимает идентификатор.
