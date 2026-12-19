#include "sales/Payment.h"
#include "sales/PaymentMethod.h"

Payment::Payment(double amount, std::shared_ptr<Receipt> receipt,
                 std::shared_ptr<PaymentMethod> method)
    : amount_(amount),
      receipt_(receipt),
      method_(method),
      successful_(false)
{
}

bool Payment::process() {
    if (method_ && method_->requiresAuthorization()) {
        successful_ = method_->authorize();
    } else {
        successful_ = true;
    }
    return successful_;
}

bool Payment::isSuccessful() const {
    return successful_;
}

double Payment::getAmount() const {
    return amount_;
}

std::shared_ptr<Receipt> Payment::getReceipt() const {
    return receipt_;
}

std::shared_ptr<PaymentMethod> Payment::getMethod() const {
    return method_;
}

void Payment::setMethod(std::shared_ptr<PaymentMethod> method) {
    method_ = method;
}

// Payment — базовый платёж: сумма, чек, способ оплаты и флаг успеха.
// process авторизует способ оплаты, если это требуется; конкретные виды оплаты переопределяют process.
