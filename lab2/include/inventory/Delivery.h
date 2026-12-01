#pragma once

#include <memory>
#include <string>
#include <vector>

class DeliveryItem;
class Supplier;
class Warehouse;

/**
 * @brief Поставка товара от поставщика.
 */
class Delivery {
public:
    Delivery(std::shared_ptr<Supplier> supplier, std::shared_ptr<Warehouse> warehouse,
             std::string deliveryDate);
    ~Delivery() = default;

    /** @brief Добавить позицию поставки. */
    void addItem(std::shared_ptr<DeliveryItem> item);
    /** @brief Завершить поставку. */
    void complete();

    std::shared_ptr<Supplier> getSupplier() const;
    std::shared_ptr<Warehouse> getWarehouse() const;
    const std::string& getDeliveryDate() const;
    bool isCompleted() const;
    const std::vector<std::shared_ptr<DeliveryItem>>& getItems() const;

private:
    std::shared_ptr<Supplier> supplier_;
    std::shared_ptr<Warehouse> warehouse_;
    std::string deliveryDate_;
    bool completed_;
    std::vector<std::shared_ptr<DeliveryItem>> items_;
};
