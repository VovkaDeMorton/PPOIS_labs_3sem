#pragma once

#include <memory>
#include <string>

class Delivery;
class Product;

/**
 * @brief Позиция поставки.
 */
class DeliveryItem {
public:
    DeliveryItem(std::shared_ptr<Product> product, int quantity, double unitCost);
    ~DeliveryItem() = default;

    /** @brief Стоимость позиции. */
    double getTotalCost() const;
    /** @brief Название товара позиции. */
    std::string getProductName() const;

    std::shared_ptr<Product> getProduct() const;
    int getQuantity() const;
    void setQuantity(int quantity);
    double getUnitCost() const;
    void setUnitCost(double unitCost);
    std::shared_ptr<Delivery> getDelivery() const;
    void setDelivery(std::shared_ptr<Delivery> delivery);

private:
    std::shared_ptr<Product> product_;
    int quantity_;
    double unitCost_;
    std::shared_ptr<Delivery> delivery_;
};
