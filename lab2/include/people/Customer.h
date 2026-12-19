#pragma once

#include "Person.h"

#include <memory>
#include <string>
#include <vector>

class LoyaltyCard;
class Receipt;

/**
 * @brief Покупатель магазина.
 */
class Customer : public Person {
public:
    Customer(std::string firstName, std::string lastName, std::string phone);
    ~Customer() override = default;

    /** @brief Добавить покупку в историю. */
    void addPurchase(std::shared_ptr<Receipt> receipt);
    /** @brief Суммарно потрачено покупателем. */
    double getTotalSpent() const;
    /** @brief Есть ли у покупателя карта лояльности. */
    bool hasLoyaltyCard() const;

    const std::string& getPhone() const;
    void setPhone(const std::string& phone);
    std::shared_ptr<LoyaltyCard> getLoyaltyCard() const;
    void setLoyaltyCard(std::shared_ptr<LoyaltyCard> card);
    const std::vector<std::shared_ptr<Receipt>>& getPurchaseHistory() const;

private:
    std::shared_ptr<LoyaltyCard> loyaltyCard_;
    std::vector<std::shared_ptr<Receipt>> purchaseHistory_;
    std::string phone_;
};
