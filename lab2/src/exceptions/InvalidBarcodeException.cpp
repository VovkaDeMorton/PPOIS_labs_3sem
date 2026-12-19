#include "exceptions/InvalidBarcodeException.h"

InvalidBarcodeException::InvalidBarcodeException(const std::string& barcode)
    : MarketException("Некорректный штрихкод: " + barcode)
{
}

// InvalidBarcodeException — некорректный штрихкод; принимает код.
