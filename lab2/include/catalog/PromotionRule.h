#pragma once

#include <memory>
#include <string>

class Promotion;

/**
 * @brief Правило акции.
 */
class PromotionRule {
public:
    PromotionRule(std::string condition, double value);
    ~PromotionRule() = default;

    /** @brief Проверить выполнение условия правила. */
    bool matches(double amount) const;
    /** @brief Текстовое описание правила. */
    std::string describe() const;

    const std::string& getCondition() const;
    void setCondition(const std::string& condition);
    double getValue() const;
    void setValue(double value);
    std::shared_ptr<Promotion> getPromotion() const;
    void setPromotion(std::shared_ptr<Promotion> promotion);

private:
    std::string condition_;
    double value_;
    std::shared_ptr<Promotion> promotion_;
};
