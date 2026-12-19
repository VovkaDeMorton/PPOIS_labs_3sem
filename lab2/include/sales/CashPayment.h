#pragma once

#include "Payment.h"

#include <string>

/**
 * @brief Оплата наличными.
 */
class CashPayment : public Payment {
public:
    CashPayment(double amount, std::shared_ptr<Receipt> receipt, double cashGiven);
    ~CashPayment() override = default;

    /** @brief Провести оплату наличными. */
    bool process() override;
    /** @brief Рассчитать сдачу. */
    double calculateChange() const;
    /** @brief Достаточно ли внесённых средств. */
    bool isEnough() const;

    double getCashGiven() const;

private:
    double cashGiven_;
    double change_;
    std::string currency_;
};
