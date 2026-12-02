#include "sales/BankCard.h"

#include <cctype>

BankCard::BankCard(std::string number, std::shared_ptr<Customer> holder, std::string expiryDate)
    : number_(number),
      holder_(holder),
      expiryDate_(expiryDate)
{
}

bool BankCard::isValid() const {
    if (number_.empty() || expiryDate_.empty()) {
        return false;
    }
    for (char c : number_) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

std::string BankCard::getMaskedNumber() const {
    if (number_.size() <= 4) {
        return number_;
    }
    return std::string(number_.size() - 4, '*') + number_.substr(number_.size() - 4);
}

const std::string& BankCard::getNumber() const {
    return number_;
}

std::shared_ptr<Customer> BankCard::getHolder() const {
    return holder_;
}

const std::string& BankCard::getExpiryDate() const {
    return expiryDate_;
}

void BankCard::setExpiryDate(const std::string& expiryDate) {
    expiryDate_ = expiryDate;
}

// BankCard — банковская карта: номер, владелец и срок действия.
// isValid требует цифровой непустой номер и заданный срок; getMaskedNumber маскирует цифры, кроме последних четырёх.
