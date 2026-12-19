#include "exceptions/ProductNotFoundException.h"

ProductNotFoundException::ProductNotFoundException(const std::string& barcode)
    : MarketException("Товар со штрихкодом " + barcode + " не найден в каталоге")
{
}

// ProductNotFoundException — товар не найден; принимает штрихкод.
// Текст сообщения собирается здесь и передаётся в MarketException.
