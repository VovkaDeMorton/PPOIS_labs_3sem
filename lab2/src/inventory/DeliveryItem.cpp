#include "inventory/DeliveryItem.h"
#include "catalog/Product.h"

DeliveryItem::DeliveryItem(std::shared_ptr<Product> product, int quantity, double unitCost)
    : product_(product),
      quantity_(quantity),
      unitCost_(unitCost)
{
}

double DeliveryItem::getTotalCost() const {
    return quantity_ * unitCost_;
}

std::string DeliveryItem::getProductName() const {
    return product_ ? product_->getName() : std::string();
}

std::shared_ptr<Product> DeliveryItem::getProduct() const {
    return product_;
}

int DeliveryItem::getQuantity() const {
    return quantity_;
}

void DeliveryItem::setQuantity(int quantity) {
    quantity_ = quantity;
}

double DeliveryItem::getUnitCost() const {
    return unitCost_;
}

void DeliveryItem::setUnitCost(double unitCost) {
    unitCost_ = unitCost;
}

std::shared_ptr<Delivery> DeliveryItem::getDelivery() const {
    return delivery_;
}

void DeliveryItem::setDelivery(std::shared_ptr<Delivery> delivery) {
    delivery_ = delivery;
}

// DeliveryItem — позиция поставки: товар, количество и цена за единицу.
// getTotalCost = количество * цена; getProductName берёт имя товара.
