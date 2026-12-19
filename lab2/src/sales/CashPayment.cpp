#include "sales/CashPayment.h"
#include "exceptions/InsufficientPaymentException.h"

CashPayment::CashPayment(double amount, std::shared_ptr<Receipt> receipt, double cashGiven)
    : Payment(amount, receipt, nullptr),
      cashGiven_(cashGiven),
      change_(0.0),
      currency_("RUB")
{
}

bool CashPayment::process() {
    if (cashGiven_ < amount_) {
        successful_ = false;
        throw InsufficientPaymentException(amount_, cashGiven_);
    }
    change_ = cashGiven_ - amount_;
    successful_ = true;
    return true;
}

double CashPayment::calculateChange() const {
    return change_;
}

bool CashPayment::isEnough() const {
    return cashGiven_ >= amount_;
}

double CashPayment::getCashGiven() const {
    return cashGiven_;
}

// CashPayment : Payment — оплата наличными с расчётом сдачи.
// process проверяет достаточность средств (иначе InsufficientPaymentException) и считает сдачу; isEnough — быстрая проверка.
