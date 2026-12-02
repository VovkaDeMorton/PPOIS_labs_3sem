#include "people/Supplier.h"

Supplier::Supplier(std::string companyName, std::shared_ptr<Address> address)
    : companyName_(companyName),
      address_(address)
{
}

void Supplier::addProduct(std::shared_ptr<Product> product) {
    if (product) {
        suppliedProducts_.push_back(product);
    }
}

void Supplier::deliver(std::shared_ptr<Product> product, int quantity) {
    if (quantity > 0) {
        addProduct(product);
    }
}

const std::string& Supplier::getCompanyName() const {
    return companyName_;
}

std::shared_ptr<Address> Supplier::getAddress() const {
    return address_;
}

void Supplier::setAddress(std::shared_ptr<Address> address) {
    address_ = address;
}

const std::vector<std::shared_ptr<Product>>& Supplier::getSuppliedProducts() const {
    return suppliedProducts_;
}

// Supplier — поставщик: название компании, адрес и список поставляемых товаров.
// addProduct добавляет товар в список, deliver оформляет поставку товара.
