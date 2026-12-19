#include "inventory/Delivery.h"
#include "inventory/DeliveryItem.h"

Delivery::Delivery(std::shared_ptr<Supplier> supplier, std::shared_ptr<Warehouse> warehouse,
                   std::string deliveryDate)
    : supplier_(supplier),
      warehouse_(warehouse),
      deliveryDate_(deliveryDate),
      completed_(false)
{
}

void Delivery::addItem(std::shared_ptr<DeliveryItem> item) {
    if (item) {
        items_.push_back(item);
    }
}

void Delivery::complete() {
    completed_ = true;
}

std::shared_ptr<Supplier> Delivery::getSupplier() const {
    return supplier_;
}

std::shared_ptr<Warehouse> Delivery::getWarehouse() const {
    return warehouse_;
}

const std::string& Delivery::getDeliveryDate() const {
    return deliveryDate_;
}

bool Delivery::isCompleted() const {
    return completed_;
}

const std::vector<std::shared_ptr<DeliveryItem>>& Delivery::getItems() const {
    return items_;
}

// Delivery — поставка: поставщик, склад, дата, флаг завершения и позиции.
// addItem добавляет позицию, complete помечает поставку завершённой.
