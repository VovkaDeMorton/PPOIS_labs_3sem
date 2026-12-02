#include "catalog/PromotionRule.h"

PromotionRule::PromotionRule(std::string condition, double value)
    : condition_(condition),
      value_(value)
{
}

bool PromotionRule::matches(double amount) const {
    if (condition_ == ">=") {
        return amount >= value_;
    }
    if (condition_ == ">") {
        return amount > value_;
    }
    if (condition_ == "<=") {
        return amount <= value_;
    }
    if (condition_ == "<") {
        return amount < value_;
    }
    if (condition_ == "==") {
        return amount == value_;
    }
    return amount >= value_;
}

std::string PromotionRule::describe() const {
    return condition_ + " " + std::to_string(value_);
}

const std::string& PromotionRule::getCondition() const {
    return condition_;
}

void PromotionRule::setCondition(const std::string& condition) {
    condition_ = condition;
}

double PromotionRule::getValue() const {
    return value_;
}

void PromotionRule::setValue(double value) {
    value_ = value;
}

std::shared_ptr<Promotion> PromotionRule::getPromotion() const {
    return promotion_;
}

void PromotionRule::setPromotion(std::shared_ptr<Promotion> promotion) {
    promotion_ = promotion;
}

// PromotionRule — правило акции: условие-оператор и пороговое значение.
// matches сравнивает сумму с порогом, describe даёт текст правила.
// condition_ хранит оператор сравнения; value_ — пороговое значение.
// По умолчанию условие трактуется как порог «не меньше».
