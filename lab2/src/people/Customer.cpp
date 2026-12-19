#include "people/Customer.h"
#include "sales/Receipt.h"

Customer::Customer(std::string firstName, std::string lastName, std::string phone)
    : Person(firstName, lastName),
      phone_(phone)
{
}

void Customer::addPurchase(std::shared_ptr<Receipt> receipt) {
    if (receipt) {
        purchaseHistory_.push_back(receipt);
    }
}

double Customer::getTotalSpent() const {
    double total = 0.0;
    for (const auto& r : purchaseHistory_) {
        if (r) {
            total += r->calculateTotal();
        }
    }
    return total;
}

bool Customer::hasLoyaltyCard() const {
    return loyaltyCard_ != nullptr;
}

const std::string& Customer::getPhone() const {
    return phone_;
}

void Customer::setPhone(const std::string& phone) {
    phone_ = phone;
}

std::shared_ptr<LoyaltyCard> Customer::getLoyaltyCard() const {
    return loyaltyCard_;
}

void Customer::setLoyaltyCard(std::shared_ptr<LoyaltyCard> card) {
    loyaltyCard_ = card;
}

const std::vector<std::shared_ptr<Receipt>>& Customer::getPurchaseHistory() const {
    return purchaseHistory_;
}

// Customer : Person — покупатель: телефон, карта лояльности и история покупок.
// addPurchase добавляет чек, getTotalSpent суммирует суммы чеков, hasLoyaltyCard — статус карты.
