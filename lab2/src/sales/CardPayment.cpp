#include "sales/CardPayment.h"
#include "sales/BankCard.h"
#include "exceptions/InvalidCardException.h"

CardPayment::CardPayment(double amount, std::shared_ptr<Receipt> receipt,
                         std::shared_ptr<BankCard> card)
    : Payment(amount, receipt, nullptr),
      card_(card)
{
}

bool CardPayment::process() {
    if (!card_) {
        successful_ = false;
        return false;
    }
    if (!card_->isValid()) {
        successful_ = false;
        throw InvalidCardException(card_->getNumber());
    }
    maskedNumber_ = card_->getMaskedNumber();
    authorizationCode_ = "AUTH-" + maskedNumber_;
    successful_ = true;
    return true;
}

std::string CardPayment::getMaskedNumber() const {
    return maskedNumber_;
}

std::shared_ptr<BankCard> CardPayment::getCard() const {
    return card_;
}

// CardPayment : Payment — оплата банковской картой.
// process проверяет карту (иная недействительная карта бросает InvalidCardException) и формирует код авторизации.
