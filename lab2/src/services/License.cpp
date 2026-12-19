#include "services/License.h"

License::License(std::string number, std::string type, const std::string& expiryDate)
    : number_(number),
      type_(type),
      expiryDate_(expiryDate)
{
}

bool License::isValid(const std::string& date) const {
    return !expiryDate_.empty() && date <= expiryDate_;
}

void License::renew(const std::string& newExpiryDate) {
    expiryDate_ = newExpiryDate;
}

const std::string& License::getNumber() const {
    return number_;
}

const std::string& License::getType() const {
    return type_;
}

const std::string& License::getExpiryDate() const {
    return expiryDate_;
}

std::shared_ptr<Store> License::getStore() const {
    return store_;
}

void License::setStore(std::shared_ptr<Store> store) {
    store_ = store;
}

// License — лицензия магазина: номер, тип, срок действия и привязка к магазину.
// isValid сравнивает дату со сроком лексикографически (строки YYYY-MM-DD); renew продлевает срок.
