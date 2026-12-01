#pragma once

#include <memory>
#include <string>

class Delivery;
class Product;

/**
 * @brief Партия товара.
 */
class Batch {
public:
    Batch(std::shared_ptr<Product> product, int quantity, std::string productionDate);
    ~Batch() = default;

    /** @brief Стоимость партии. */
    double getTotalCost() const;
    /** @brief Опустошена ли партия. */
    bool isDepleted() const;

    std::shared_ptr<Product> getProduct() const;
    int getQuantity() const;
    void setQuantity(int quantity);
    const std::string& getProductionDate() const;
    std::shared_ptr<Delivery> getDelivery() const;
    void setDelivery(std::shared_ptr<Delivery> delivery);

private:
    std::shared_ptr<Product> product_;
    int quantity_;
    std::string productionDate_;
    std::shared_ptr<Delivery> delivery_;
};
