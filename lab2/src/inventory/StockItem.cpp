#include "inventory/StockItem.h"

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

StockItem::StockItem(std::shared_ptr<Product> product, int quantity, std::string expiryDate)
    : product_(product),
      quantity_(quantity),
      expiryDate_(expiryDate)
{
}

bool StockItem::isExpired() const {
    return !expiryDate_.empty() && expiryDate_ < currentDate();
}

void StockItem::increase(int amount) {
    if (amount > 0) {
        quantity_ += amount;
    }
}

void StockItem::decrease(int amount) {
    if (amount > 0) {
        quantity_ -= amount;
    }
}

std::shared_ptr<Product> StockItem::getProduct() const {
    return product_;
}

int StockItem::getQuantity() const {
    return quantity_;
}

void StockItem::setQuantity(int quantity) {
    quantity_ = quantity;
}

const std::string& StockItem::getExpiryDate() const {
    return expiryDate_;
}

void StockItem::setExpiryDate(const std::string& expiryDate) {
    expiryDate_ = expiryDate;
}

std::shared_ptr<Warehouse> StockItem::getWarehouse() const {
    return warehouse_;
}

void StockItem::setWarehouse(std::shared_ptr<Warehouse> warehouse) {
    warehouse_ = warehouse;
}

// StockItem — позиция товара на складе: товар, количество и срок годности.
// increase/decrease меняют количество; isExpired сравнивает срок с текущей датой.
// Текущая дата в формате YYYY-MM-DD.
// Пустой срок годности считается «без ограничения».
