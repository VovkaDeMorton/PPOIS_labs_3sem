#pragma once

#include <memory>
#include <string>

class Product;
class Warehouse;

/**
 * @brief Позиция товара на складе.
 */
class StockItem {
public:
    StockItem(std::shared_ptr<Product> product, int quantity, std::string expiryDate);
    ~StockItem() = default;

    /** @brief Просрочен ли товар. */
    bool isExpired() const;
    /** @brief Увеличить количество. */
    void increase(int amount);
    /** @brief Уменьшить количество. */
    void decrease(int amount);

    std::shared_ptr<Product> getProduct() const;
    int getQuantity() const;
    void setQuantity(int quantity);
    const std::string& getExpiryDate() const;
    void setExpiryDate(const std::string& expiryDate);
    std::shared_ptr<Warehouse> getWarehouse() const;
    void setWarehouse(std::shared_ptr<Warehouse> warehouse);

private:
    std::shared_ptr<Product> product_;
    int quantity_;
    std::string expiryDate_;
    std::shared_ptr<Warehouse> warehouse_;
};
