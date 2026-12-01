#pragma once

#include <memory>
#include <string>
#include <vector>

class InventoryRecord;
class Warehouse;

/**
 * @brief Инвентаризация склада.
 */
class Inventory {
public:
    Inventory(std::shared_ptr<Warehouse> warehouse, std::string lastCheckDate);
    ~Inventory() = default;

    /** @brief Провести инвентаризацию. */
    void performCheck();
    /** @brief Найти расхождения по записям. */
    std::vector<std::shared_ptr<InventoryRecord>> findDiscrepancies() const;

    std::shared_ptr<Warehouse> getWarehouse() const;
    const std::string& getLastCheckDate() const;
    void setLastCheckDate(const std::string& lastCheckDate);
    const std::vector<std::shared_ptr<InventoryRecord>>& getRecords() const;
    void addRecord(std::shared_ptr<InventoryRecord> record);

private:
    std::shared_ptr<Warehouse> warehouse_;
    std::string lastCheckDate_;
    std::vector<std::shared_ptr<InventoryRecord>> records_;
};
