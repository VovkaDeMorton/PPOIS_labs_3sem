#include "sales/OnlineOrder.h"
#include "store/Address.h"

namespace {
int nextTrackingId() {
    static int counter = 1000;
    return ++counter;
}
}

OnlineOrder::OnlineOrder(std::shared_ptr<Customer> customer, std::shared_ptr<Basket> basket,
                         std::shared_ptr<Address> deliveryAddress)
    : Order(customer, basket),
      deliveryAddress_(deliveryAddress),
      trackingNumber_("TRK-" + std::to_string(nextTrackingId()))
{
}

std::string OnlineOrder::track() const {
    return "Заказ " + trackingNumber_ + ", статус: " + status_;
}

std::shared_ptr<Address> OnlineOrder::getDeliveryAddress() const {
    return deliveryAddress_;
}

void OnlineOrder::setPaymentMethod(std::shared_ptr<PaymentMethod> method) {
    paymentMethod_ = method;
}

std::shared_ptr<PaymentMethod> OnlineOrder::getPaymentMethod() const {
    return paymentMethod_;
}

// OnlineOrder : Order — онлайн-заказ с адресом доставки и способом оплаты.
// track возвращает номер отслеживания и статус; номер генерируется автоматически при создании заказа.
