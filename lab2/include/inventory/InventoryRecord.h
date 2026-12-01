#pragma once

#include <memory>

class Inventory;
class StockItem;

/**
 * @brief Запись инвентаризации по одной позиции.
 */
class InventoryRecord {
public:
    InventoryRecord(std::shared_ptr<StockItem> stockItem, int expectedQuantity,
                    int actualQuantity);
    ~InventoryRecord() = default;

    /** @brief Расхождение (факт минус ожидание). */
    int getDiscrepancy() const;
    /** @brief Совпадает ли учёт с фактом. */
    bool isConsistent() const;

    std::shared_ptr<StockItem> getStockItem() const;
    int getExpectedQuantity() const;
    int getActualQuantity() const;
    void setActualQuantity(int actualQuantity);
    std::shared_ptr<Inventory> getInventory() const;
    void setInventory(std::shared_ptr<Inventory> inventory);

private:
    std::shared_ptr<StockItem> stockItem_;
    int expectedQuantity_;
    int actualQuantity_;
    std::shared_ptr<Inventory> inventory_;
};
