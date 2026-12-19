#include "exceptions/MarketException.h"

MarketException::MarketException(const std::string& message)
    : std::runtime_error(message)
{
}

// MarketException — базовое исключение домена, наследник std::runtime_error.
// От него наследуются все собственные исключения проекта.
