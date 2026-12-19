#include "sales/Basket.h"
#include "sales/ReceiptItem.h"

#include <ctime>

namespace {
std::string currentDate() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    char buffer[11];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", local);
    return std::string(buffer);
}
}

Basket::Basket(std::shared_ptr<Customer> customer)
    : customer_(customer),
      created_(currentDate())
{
}

void Basket::addItem(std::shared_ptr<ReceiptItem> item) {
    if (item) {
        items_.push_back(item);
    }
}

double Basket::getTotal() const {
    double total = 0.0;
    for (const auto& item : items_) {
        if (item) {
            total += item->getSubtotal();
        }
    }
    return total;
}

void Basket::clear() {
    items_.clear();
}

std::shared_ptr<Customer> Basket::getCustomer() const {
    return customer_;
}

const std::vector<std::shared_ptr<ReceiptItem>>& Basket::getItems() const {
    return items_;
}

// Basket — корзина покупателя: покупатель, позиции и дата создания (YYYY-MM-DD из системных часов).
// addItem копит позиции, getTotal суммирует их стоимость, clear очищает корзину.
