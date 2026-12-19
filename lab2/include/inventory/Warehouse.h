#pragma once

#include <memory>
#include <vector>

class Address;
class Product;
class StockItem;
class StorageZone;

/**
 * @brief Склад магазина.
 */
class Warehouse {
public:
    Warehouse(std::shared_ptr<Address> address, int capacity);
    ~Warehouse() = default;

    /** @brief Добавить зону хранения. */
    void addZone(std::shared_ptr<StorageZone> zone);
    /** @brief Добавить позицию товара на склад. @return true, если было место. */
    bool addStock(std::shared_ptr<StockItem> item);
    /** @brief Зарезервировать товар. @return true, если удалось. */
    bool reserveStock(std::shared_ptr<Product> product, int quantity);
    /** @brief Общее количество единиц на складе. */
    int getTotalQuantity() const;

    std::shared_ptr<Address> getAddress() const;
    void setAddress(std::shared_ptr<Address> address);
    int getCapacity() const;
    const std::vector<std::shared_ptr<StorageZone>>& getZones() const;
    const std::vector<std::shared_ptr<StockItem>>& getStock() const;

private:
    std::shared_ptr<Address> address_;
    int capacity_;
    std::vector<std::shared_ptr<StorageZone>> zones_;
    std::vector<std::shared_ptr<StockItem>> stock_;
};
