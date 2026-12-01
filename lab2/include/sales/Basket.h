#pragma once

#include <memory>
#include <string>
#include <vector>

class Customer;
class ReceiptItem;

/**
 * @brief Корзина покупателя.
 */
class Basket {
public:
    Basket(std::shared_ptr<Customer> customer);
    ~Basket() = default;

    /** @brief Добавить позицию в корзину. */
    void addItem(std::shared_ptr<ReceiptItem> item);
    /** @brief Итоговая сумма корзины. */
    double getTotal() const;
    /** @brief Очистить корзину. */
    void clear();

    std::shared_ptr<Customer> getCustomer() const;
    const std::vector<std::shared_ptr<ReceiptItem>>& getItems() const;

private:
    std::shared_ptr<Customer> customer_;
    std::vector<std::shared_ptr<ReceiptItem>> items_;
    std::string created_;
};
