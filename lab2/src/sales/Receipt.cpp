#include "sales/Receipt.h"
#include "sales/ReceiptItem.h"

Receipt::Receipt(std::shared_ptr<Customer> customer, std::shared_ptr<Cashier> cashier)
    : customer_(customer),
      cashier_(cashier),
      closed_(false)
{
}

void Receipt::addItem(std::shared_ptr<ReceiptItem> item) {
    if (item) {
        items_.push_back(item);
    }
}

double Receipt::calculateTotal() const {
    double total = 0.0;
    for (const auto& item : items_) {
        if (item) {
            total += item->getSubtotal();
        }
    }
    return total;
}

void Receipt::close() {
    closed_ = true;
}

std::shared_ptr<Customer> Receipt::getCustomer() const {
    return customer_;
}

std::shared_ptr<Cashier> Receipt::getCashier() const {
    return cashier_;
}

const std::vector<std::shared_ptr<ReceiptItem>>& Receipt::getItems() const {
    return items_;
}

std::shared_ptr<Payment> Receipt::getPayment() const {
    return payment_;
}

void Receipt::setPayment(std::shared_ptr<Payment> payment) {
    payment_ = payment;
}

bool Receipt::isClosed() const {
    return closed_;
}

// Receipt — кассовый чек: покупатель, кассир, позиции, оплата и флаг закрытия.
// calculateTotal суммирует подытоги позиций; close помечает чек закрытым.
