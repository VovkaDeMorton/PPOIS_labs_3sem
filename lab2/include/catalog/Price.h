#pragma once

#include <memory>
#include <string>

class Discount;

/**
 * @brief Цена товара.
 */
class Price {
public:
    Price(double amount, std::string currency);
    ~Price() = default;

    /** @brief Итоговая сумма с учётом скидки. */
    double getFinalAmount() const;
    /** @brief Применить скидку к цене. */
    void applyDiscount(std::shared_ptr<Discount> discount);
    /** @brief Форматированная строка цены. */
    std::string format() const;

    double getAmount() const;
    void setAmount(double amount);
    const std::string& getCurrency() const;
    void setCurrency(const std::string& currency);
    std::shared_ptr<Discount> getDiscount() const;

private:
    double amount_;
    std::string currency_;
    std::shared_ptr<Discount> discount_;
};
