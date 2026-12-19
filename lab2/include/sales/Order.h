#pragma once

#include <memory>
#include <string>

class Basket;
class Customer;
class Delivery;

/**
 * @brief Заказ покупателя.
 */
class Order {
public:
    Order(std::shared_ptr<Customer> customer, std::shared_ptr<Basket> basket);
    virtual ~Order() = default;

    /** @brief Оформить заказ. */
    virtual void place();
    /** @brief Отменить заказ. */
    void cancel();
    /** @brief Текущий статус заказа. */
    std::string getStatus() const;

    std::shared_ptr<Customer> getCustomer() const;
    std::shared_ptr<Basket> getBasket() const;
    std::shared_ptr<Delivery> getDelivery() const;
    void setDelivery(std::shared_ptr<Delivery> delivery);

protected:
    std::shared_ptr<Customer> customer_;
    std::shared_ptr<Basket> basket_;
    std::shared_ptr<Delivery> delivery_;
    std::string status_;
};
