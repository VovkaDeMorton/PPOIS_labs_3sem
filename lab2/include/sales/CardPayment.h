#pragma once

#include "Payment.h"

#include <memory>
#include <string>

class BankCard;

/**
 * @brief Оплата банковской картой.
 */
class CardPayment : public Payment {
public:
    CardPayment(double amount, std::shared_ptr<Receipt> receipt,
                std::shared_ptr<BankCard> card);
    ~CardPayment() override = default;

    /** @brief Провести оплату картой. */
    bool process() override;
    /** @brief Маскированный номер карты. */
    std::string getMaskedNumber() const;

    std::shared_ptr<BankCard> getCard() const;

private:
    std::shared_ptr<BankCard> card_;
    std::string authorizationCode_;
    std::string maskedNumber_;
};
