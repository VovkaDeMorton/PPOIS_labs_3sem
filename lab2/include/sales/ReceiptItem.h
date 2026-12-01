#pragma once

#include <memory>
#include <string>

class Product;
class Receipt;

/**
 * @brief Позиция чека (строка продажи).
 */
class ReceiptItem {
public:
    ReceiptItem(std::shared_ptr<Product> product, int quantity, double unitPrice);
    ~ReceiptItem() = default;

    /** @brief Стоимость позиции. */
    double getSubtotal() const;
    /** @brief Применить скидку к позиции. */
    void applyDiscount(double percent);
    /** @brief Текстовое описание позиции. */
    std::string describe() const;

    std::shared_ptr<Product> getProduct() const;
    int getQuantity() const;
    void setQuantity(int quantity);
    double getUnitPrice() const;
    void setUnitPrice(double unitPrice);
    std::shared_ptr<Receipt> getReceipt() const;
    void setReceipt(std::shared_ptr<Receipt> receipt);

private:
    std::shared_ptr<Product> product_;
    int quantity_;
    double unitPrice_;
    std::shared_ptr<Receipt> receipt_;
};
