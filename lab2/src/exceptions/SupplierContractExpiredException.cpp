#include "exceptions/SupplierContractExpiredException.h"

SupplierContractExpiredException::SupplierContractExpiredException(const std::string& supplierName)
    : MarketException("Истёк договор с поставщиком \"" + supplierName + "\"")
{
}

// SupplierContractExpiredException — истёк договор; принимает имя поставщика.
