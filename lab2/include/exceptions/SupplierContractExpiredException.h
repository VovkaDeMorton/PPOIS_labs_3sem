#pragma once

#include "MarketException.h"

#include <string>

/**
 * @brief Истёк договор с поставщиком.
 */
class SupplierContractExpiredException : public MarketException {
public:
    explicit SupplierContractExpiredException(const std::string& supplierName);
    ~SupplierContractExpiredException() override = default;
};
