#pragma once

#include <memory>
#include <string>
#include <vector>

class StockItem;
class Warehouse;

/**
 * @brief Зона хранения на складе.
 */
class StorageZone {
public:
    StorageZone(std::string name, int capacity);
    ~StorageZone() = default;

    /** @brief Добавить позицию в зону. @return true, если было место. */
    bool addItem(std::shared_ptr<StockItem> item);
    /** @brief Есть ли свободное место. */
    bool hasFreeSpace() const;

    const std::string& getName() const;
    int getCapacity() const;
    int getUsedSpace() const;
    std::shared_ptr<Warehouse> getWarehouse() const;
    void setWarehouse(std::shared_ptr<Warehouse> warehouse);
    const std::vector<std::shared_ptr<StockItem>>& getItems() const;

private:
    std::string name_;
    int capacity_;
    std::vector<std::shared_ptr<StockItem>> items_;
    std::shared_ptr<Warehouse> warehouse_;
};
