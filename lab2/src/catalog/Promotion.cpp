#include "catalog/Promotion.h"
#include "catalog/Product.h"
#include "catalog/PromotionRule.h"

Promotion::Promotion(std::string title)
    : title_(title)
{
}

void Promotion::addRule(std::shared_ptr<PromotionRule> rule) {
    if (rule) {
        rules_.push_back(rule);
    }
}

void Promotion::addProduct(std::shared_ptr<Product> product) {
    if (product) {
        products_.push_back(product);
    }
}

bool Promotion::isApplicable(std::shared_ptr<Product> product) const {
    if (!product) {
        return false;
    }
    for (const auto& p : products_) {
        if (p && p->getName() == product->getName()) {
            return true;
        }
    }
    return false;
}

const std::string& Promotion::getTitle() const {
    return title_;
}

void Promotion::setTitle(const std::string& title) {
    title_ = title;
}

const std::vector<std::shared_ptr<PromotionRule>>& Promotion::getRules() const {
    return rules_;
}

const std::vector<std::shared_ptr<Product>>& Promotion::getProducts() const {
    return products_;
}

// Promotion — акция: заголовок, список правил и список товаров-участников.
// isApplicable проверяет участие товара в акции (по имени).
