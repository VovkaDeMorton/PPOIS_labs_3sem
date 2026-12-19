#include "catalog/ProductCategory.h"
#include "catalog/Product.h"

ProductCategory::ProductCategory(std::string name, std::string description)
    : name_(name),
      description_(description)
{
}

void ProductCategory::addProduct(std::shared_ptr<Product> product) {
    if (product) {
        products_.push_back(product);
    }
}

void ProductCategory::removeProduct(const std::string& productName) {
    for (auto it = products_.begin(); it != products_.end(); ++it) {
        if (*it && (*it)->getName() == productName) {
            products_.erase(it);
            return;
        }
    }
}

std::size_t ProductCategory::countProducts() const {
    return products_.size();
}

const std::string& ProductCategory::getName() const {
    return name_;
}

const std::string& ProductCategory::getDescription() const {
    return description_;
}

void ProductCategory::setDescription(const std::string& description) {
    description_ = description;
}

const std::vector<std::shared_ptr<Product>>& ProductCategory::getProducts() const {
    return products_;
}

// ProductCategory — категория товаров: название, описание и список товаров.
// addProduct добавляет товар, removeProduct удаляет по имени, countProducts считает.
