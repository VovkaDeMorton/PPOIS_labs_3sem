#include "sales/PaymentMethod.h"

PaymentMethod::PaymentMethod(std::string name, bool requiresAuthorization)
    : name_(name),
      requiresAuthorization_(requiresAuthorization)
{
}

bool PaymentMethod::authorize() {
    return true;
}

std::string PaymentMethod::describe() const {
    return name_;
}

const std::string& PaymentMethod::getName() const {
    return name_;
}

bool PaymentMethod::requiresAuthorization() const {
    return requiresAuthorization_;
}

// PaymentMethod — способ оплаты: название и признак необходимости авторизации.
// authorize по умолчанию успешна; describe возвращает название способа.
