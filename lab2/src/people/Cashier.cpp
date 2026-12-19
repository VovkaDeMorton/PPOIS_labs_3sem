#include "people/Cashier.h"
#include "sales/Payment.h"

Cashier::Cashier(std::string firstName, std::string lastName, std::string employeeId)
    : Employee(firstName, lastName, employeeId, "Кассир"),
      shiftActive_(false),
      totalProcessed_(0.0)
{
}

void Cashier::openShift() {
    shiftActive_ = true;
}

void Cashier::closeShift() {
    shiftActive_ = false;
}

bool Cashier::processPayment(std::shared_ptr<Payment> payment) {
    if (!payment || !payment->process()) {
        return false;
    }
    totalProcessed_ += payment->getAmount();
    return true;
}

bool Cashier::isShiftActive() const {
    return shiftActive_;
}

std::shared_ptr<CashRegister> Cashier::getCashRegister() const {
    return cashRegister_;
}

void Cashier::setCashRegister(std::shared_ptr<CashRegister> cashRegister) {
    cashRegister_ = cashRegister;
}

double Cashier::getTotalProcessed() const {
    return totalProcessed_;
}

// Cashier : Employee — кассир: касса, флаг смены и сумма обработанных оплат.
// openShift/closeShift управляют сменой; processPayment проводит оплату и копит сумму.
