#include "sales/Transaction.h"

Transaction::Transaction(std::shared_ptr<Payment> payment, std::shared_ptr<CashRegister> cashRegister,
                         std::string timestamp)
    : payment_(payment),
      register_(cashRegister),
      timestamp_(timestamp),
      committed_(false)
{
}

void Transaction::commit() {
    committed_ = true;
}

void Transaction::rollback() {
    committed_ = false;
}

std::shared_ptr<Payment> Transaction::getPayment() const {
    return payment_;
}

std::shared_ptr<CashRegister> Transaction::getRegister() const {
    return register_;
}

const std::string& Transaction::getTimestamp() const {
    return timestamp_;
}

bool Transaction::isCommitted() const {
    return committed_;
}

// Transaction — транзакция: платёж, касса, метка времени и флаг фиксации.
// commit/rollback переключают флаг committed_; getTimestamp возвращает метку времени.
