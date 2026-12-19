#pragma once

#include "Order.h"

#include <memory>
#include <string>

class Address;
class PaymentMethod;

/**
 * @brief Онлайн-заказ с доставкой.
 */
class OnlineOrder : public Order {
public:
    OnlineOrder(std::shared_ptr<Customer> customer, std::shared_ptr<Basket> basket,
                std::shared_ptr<Address> deliveryAddress);
    ~OnlineOrder() override = default;

    /** @brief Отследить заказ. @return строка трекинга. */
    std::string track() const;
    /** @brief Адрес доставки заказа. */
    std::shared_ptr<Address> getDeliveryAddress() const;

    void setPaymentMethod(std::shared_ptr<PaymentMethod> method);
    std::shared_ptr<PaymentMethod> getPaymentMethod() const;

private:
    std::shared_ptr<Address> deliveryAddress_;
    std::shared_ptr<PaymentMethod> paymentMethod_;
    std::string trackingNumber_;
};
