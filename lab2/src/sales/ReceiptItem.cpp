#include "sales/ReceiptItem.h"
#include "catalog/Product.h"
#include "exceptions/InvalidDiscountException.h"

ReceiptItem::ReceiptItem(std::shared_ptr<Product> product, int quantity, double unitPrice)
    : product_(product),
      quantity_(quantity),
      unitPrice_(unitPrice)
{
}

double ReceiptItem::getSubtotal() const {
    return unitPrice_ * quantity_;
}

void ReceiptItem::applyDiscount(double percent) {
    if (percent < 0.0 || percent > 100.0) {
        throw InvalidDiscountException(percent);
    }
    unitPrice_ = unitPrice_ * (1.0 - percent / 100.0);
}

std::string ReceiptItem::describe() const {
    std::string name = product_ ? product_->getName() : "?";
    return name + " x" + std::to_string(quantity_) + " = " + std::to_string(getSubtotal());
}

std::shared_ptr<Product> ReceiptItem::getProduct() const {
    return product_;
}

int ReceiptItem::getQuantity() const {
    return quantity_;
}

void ReceiptItem::setQuantity(int quantity) {
    quantity_ = quantity;
}

double ReceiptItem::getUnitPrice() const {
    return unitPrice_;
}

void ReceiptItem::setUnitPrice(double unitPrice) {
    unitPrice_ = unitPrice;
}

std::shared_ptr<Receipt> ReceiptItem::getReceipt() const {
    return receipt_;
}

void ReceiptItem::setReceipt(std::shared_ptr<Receipt> receipt) {
    receipt_ = receipt;
}

// ReceiptItem — позиция чека: товар, количество и цена за единицу.
// getSubtotal = цена × количество; applyDiscount уменьшает цену, проверяя допустимый процент.
