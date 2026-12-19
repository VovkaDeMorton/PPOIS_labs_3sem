#pragma once

#include <memory>
#include <string>

class Promotion;

/**
 * @brief Скидка на товар.
 */
class Discount {
public:
    Discount(double percent, std::string validFrom, std::string validTo);
    ~Discount() = default;

    /** @brief Активна ли скидка в текущий момент. */
    bool isActive() const;
    /** @brief Применить скидку к сумме. */
    double apply(double amount) const;

    double getPercent() const;
    void setPercent(double percent);
    const std::string& getValidFrom() const;
    const std::string& getValidTo() const;
    std::shared_ptr<Promotion> getPromotion() const;
    void setPromotion(std::shared_ptr<Promotion> promotion);

private:
    double percent_;
    std::string validFrom_;
    std::string validTo_;
    std::shared_ptr<Promotion> promotion_;
};
