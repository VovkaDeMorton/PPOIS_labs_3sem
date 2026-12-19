#include "sales/Order.h"

Order::Order(std::shared_ptr<Customer> customer, std::shared_ptr<Basket> basket)
    : customer_(customer),
      basket_(basket),
      status_("Новый")
{
}

void Order::place() {
    status_ = "Оформлен";
}

void Order::cancel() {
    status_ = "Отменён";
}

std::string Order::getStatus() const {
    return status_;
}

std::shared_ptr<Customer> Order::getCustomer() const {
    return customer_;
}

std::shared_ptr<Basket> Order::getBasket() const {
    return basket_;
}

std::shared_ptr<Delivery> Order::getDelivery() const {
    return delivery_;
}

void Order::setDelivery(std::shared_ptr<Delivery> delivery) {
    delivery_ = delivery;
}

// Order — заказ покупателя: покупатель, корзина, доставка и статус.
// place переводит заказ в статус «Оформлен», cancel — в «Отменён»; OnlineOrder наследует это поведение.
