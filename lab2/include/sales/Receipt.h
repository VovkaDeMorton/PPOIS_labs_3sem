#pragma once

#include <memory>
#include <vector>

class Cashier;
class Customer;
class Payment;
class ReceiptItem;

/**
 * @brief Кассовый чек.
 */
class Receipt {
public:
    Receipt(std::shared_ptr<Customer> customer, std::shared_ptr<Cashier> cashier);
    ~Receipt() = default;

    /** @brief Добавить позицию в чек. */
    void addItem(std::shared_ptr<ReceiptItem> item);
    /** @brief Итоговая сумма чека. */
    double calculateTotal() const;
    /** @brief Закрыть чек. */
    void close();

    std::shared_ptr<Customer> getCustomer() const;
    std::shared_ptr<Cashier> getCashier() const;
    const std::vector<std::shared_ptr<ReceiptItem>>& getItems() const;
    std::shared_ptr<Payment> getPayment() const;
    void setPayment(std::shared_ptr<Payment> payment);
    bool isClosed() const;

private:
    std::vector<std::shared_ptr<ReceiptItem>> items_;
    std::shared_ptr<Customer> customer_;
    std::shared_ptr<Cashier> cashier_;
    std::shared_ptr<Payment> payment_;
    bool closed_;
};
