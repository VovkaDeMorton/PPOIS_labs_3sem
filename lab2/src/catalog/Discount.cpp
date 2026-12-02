#include "catalog/Discount.h"
#include "exceptions/InvalidDiscountException.h"

Discount::Discount(double percent, std::string validFrom, std::string validTo)
    : percent_(percent),
      validFrom_(validFrom),
      validTo_(validTo)
{
    if (percent_ < 0.0 || percent_ > 100.0) {
        throw InvalidDiscountException(percent_);
    }
}

bool Discount::isActive() const {
    return percent_ > 0.0 && validFrom_ <= validTo_;
}

double Discount::apply(double amount) const {
    return amount * (1.0 - percent_ / 100.0);
}

double Discount::getPercent() const {
    return percent_;
}

void Discount::setPercent(double percent) {
    if (percent < 0.0 || percent > 100.0) {
        throw InvalidDiscountException(percent);
    }
    percent_ = percent;
}

const std::string& Discount::getValidFrom() const {
    return validFrom_;
}

const std::string& Discount::getValidTo() const {
    return validTo_;
}

std::shared_ptr<Promotion> Discount::getPromotion() const {
    return promotion_;
}

void Discount::setPromotion(std::shared_ptr<Promotion> promotion) {
    promotion_ = promotion;
}

// Discount — скидка на товар: процент и период действия (строки YYYY-MM-DD).
// Процент валидируется исключением; isActive не читает системные часы, apply уменьшает сумму.
// Скидка активна, если процент задан и период действия не пустой/не перевёрнут.
// Дата берётся из строкового периода (формат YYYY-MM-DD), системные часы не читаются.
