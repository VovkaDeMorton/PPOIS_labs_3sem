#include "catalog/Brand.h"

Brand::Brand(std::string name, std::string country)
    : name_(name),
      country_(country)
{
}

void Brand::addProduct(std::shared_ptr<Product> product) {
    if (product) {
        products_.push_back(product);
    }
}

std::size_t Brand::getProductCount() const {
    return products_.size();
}

const std::string& Brand::getName() const {
    return name_;
}

const std::string& Brand::getCountry() const {
    return country_;
}

void Brand::setCountry(const std::string& country) {
    country_ = country;
}

const std::vector<std::shared_ptr<Product>>& Brand::getProducts() const {
    return products_;
}

// Brand — торговый бренд: название, страна и список своих товаров (shared_ptr<Product>).
// addProduct добавляет товар, getProductCount считает их количество.
