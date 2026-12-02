#include "catalog/Product.h"
#include "catalog/Barcode.h"
#include "catalog/Price.h"
#include "catalog/Discount.h"
#include "catalog/ProductCategory.h"

Product::Product(std::string name, std::shared_ptr<Barcode> barcode,
                 std::shared_ptr<ProductCategory> category)
    : name_(name),
      barcode_(barcode),
      category_(category)
{
}

double Product::getFinalPrice() const {
    if (price_) {
        return price_->getFinalAmount();
    }
    return 0.0;
}

void Product::applyDiscount(double percent) {
    if (price_) {
        auto discount = std::make_shared<Discount>(percent, "0000-00-00", "9999-12-31");
        price_->applyDiscount(discount);
    }
}

bool Product::isAvailable() const {
    return barcode_ != nullptr && price_ != nullptr;
}

const std::string& Product::getName() const {
    return name_;
}

void Product::setName(const std::string& name) {
    name_ = name;
}

std::shared_ptr<Barcode> Product::getBarcode() const {
    return barcode_;
}

void Product::setBarcode(std::shared_ptr<Barcode> barcode) {
    barcode_ = barcode;
}

std::shared_ptr<ProductCategory> Product::getCategory() const {
    return category_;
}

void Product::setCategory(std::shared_ptr<ProductCategory> category) {
    category_ = category;
}

std::shared_ptr<Supplier> Product::getSupplier() const {
    return supplier_;
}

void Product::setSupplier(std::shared_ptr<Supplier> supplier) {
    supplier_ = supplier;
}

std::shared_ptr<Price> Product::getPrice() const {
    return price_;
}

void Product::setPrice(std::shared_ptr<Price> price) {
    price_ = price;
}

// Product — товар магазина: имя, штрихкод, категория, поставщик и цена.
// getFinalPrice берётся из Price; applyDiscount прокидывает скидку в цену.
// Скидка применяется через цену; период действия — заведомо широкий.
