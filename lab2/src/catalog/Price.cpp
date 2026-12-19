#include "catalog/Price.h"
#include "catalog/Discount.h"
#include "exceptions/InvalidPriceException.h"

Price::Price(double amount, std::string currency)
    : amount_(amount),
      currency_(currency)
{
    if (amount_ < 0.0) {
        throw InvalidPriceException(amount_);
    }
}

double Price::getFinalAmount() const {
    if (discount_ && discount_->isActive()) {
        return discount_->apply(amount_);
    }
    return amount_;
}

void Price::applyDiscount(std::shared_ptr<Discount> discount) {
    discount_ = discount;
}

std::string Price::format() const {
    return std::to_string(getFinalAmount()) + " " + currency_;
}

double Price::getAmount() const {
    return amount_;
}

void Price::setAmount(double amount) {
    if (amount < 0.0) {
        throw InvalidPriceException(amount);
    }
    amount_ = amount;
}

const std::string& Price::getCurrency() const {
    return currency_;
}

void Price::setCurrency(const std::string& currency) {
    currency_ = currency;
}

std::shared_ptr<Discount> Price::getDiscount() const {
    return discount_;
}

// Price — цена товара: сумма, валюта и необязательная скидка.
// getFinalAmount учитывает активную скидку; отрицательная цена — исключение.
