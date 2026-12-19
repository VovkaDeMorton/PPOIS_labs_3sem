#include "inventory/SupplierContract.h"

#include <ctime>

namespace {
std::string currentDate() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    char buffer[11];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", local);
    return std::string(buffer);
}
}

SupplierContract::SupplierContract(std::shared_ptr<Supplier> supplier, std::shared_ptr<Store> store,
                                   std::string expiryDate)
    : supplier_(supplier),
      store_(store),
      expiryDate_(expiryDate)
{
}

bool SupplierContract::isExpired() const {
    return !expiryDate_.empty() && expiryDate_ < currentDate();
}

void SupplierContract::renew(const std::string& newExpiryDate) {
    expiryDate_ = newExpiryDate;
}

std::shared_ptr<Supplier> SupplierContract::getSupplier() const {
    return supplier_;
}

std::shared_ptr<Store> SupplierContract::getStore() const {
    return store_;
}

const std::string& SupplierContract::getExpiryDate() const {
    return expiryDate_;
}

// SupplierContract — договор с поставщиком: поставщик, магазин и дата окончания.
// isExpired сравнивает дату с текущей; renew продлевает договор до новой даты.
// Текущая дата в формате YYYY-MM-DD.
