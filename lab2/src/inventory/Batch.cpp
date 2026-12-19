#include "inventory/Batch.h"
#include "catalog/Product.h"

Batch::Batch(std::shared_ptr<Product> product, int quantity, std::string productionDate)
    : product_(product),
      quantity_(quantity),
      productionDate_(productionDate)
{
}

double Batch::getTotalCost() const {
    if (!product_) {
        return 0.0;
    }
    return product_->getFinalPrice() * quantity_;
}

bool Batch::isDepleted() const {
    return quantity_ <= 0;
}

std::shared_ptr<Product> Batch::getProduct() const {
    return product_;
}

int Batch::getQuantity() const {
    return quantity_;
}

void Batch::setQuantity(int quantity) {
    quantity_ = quantity;
}

const std::string& Batch::getProductionDate() const {
    return productionDate_;
}

std::shared_ptr<Delivery> Batch::getDelivery() const {
    return delivery_;
}

void Batch::setDelivery(std::shared_ptr<Delivery> delivery) {
    delivery_ = delivery;
}

// Batch — партия товара: товар, количество и дата производства.
// getTotalCost = цена товара * количество; isDepleted — пустая партия.
