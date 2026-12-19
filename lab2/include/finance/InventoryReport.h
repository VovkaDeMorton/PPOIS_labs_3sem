#pragma once

#include <memory>
#include <string>
#include <vector>

class Inventory;
class StockItem;
class Warehouse;

/**
 * @brief Отчёт о состоянии склада.
 */
class InventoryReport {
public:
    InventoryReport(std::shared_ptr<Warehouse> warehouse, const std::string& date);
    ~InventoryReport() = default;

    /** @brief Сформировать отчёт по данным инвентаризации. */
    void generate(std::shared_ptr<Inventory> inventory);
    /** @brief Общее количество единиц на складе. */
    int totalQuantity() const;
    /** @brief Позиции с количеством ниже порога. @return Список дефицитных позиций. */
    std::vector<std::shared_ptr<StockItem>> findShortages(int threshold) const;

    std::shared_ptr<Warehouse> getWarehouse() const;
    const std::string& getDate() const;
    const std::vector<std::shared_ptr<StockItem>>& getItems() const;

private:
    std::string date_;
    int totalQuantity_;
    std::vector<std::shared_ptr<StockItem>> items_;
    std::shared_ptr<Warehouse> warehouse_;
    std::shared_ptr<Inventory> inventory_;
};
