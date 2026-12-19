#pragma once

#include <memory>
#include <string>
#include <vector>

class Product;
class PromotionRule;

/**
 * @brief Акция (маркетинговое предложение).
 */
class Promotion {
public:
    Promotion(std::string title);
    ~Promotion() = default;

    /** @brief Добавить правило акции. */
    void addRule(std::shared_ptr<PromotionRule> rule);
    /** @brief Добавить товар, участвующий в акции. */
    void addProduct(std::shared_ptr<Product> product);
    /** @brief Применима ли акция к товару. */
    bool isApplicable(std::shared_ptr<Product> product) const;

    const std::string& getTitle() const;
    void setTitle(const std::string& title);
    const std::vector<std::shared_ptr<PromotionRule>>& getRules() const;
    const std::vector<std::shared_ptr<Product>>& getProducts() const;

private:
    std::string title_;
    std::vector<std::shared_ptr<PromotionRule>> rules_;
    std::vector<std::shared_ptr<Product>> products_;
};
