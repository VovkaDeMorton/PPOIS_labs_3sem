#include "finance/InventoryReport.h"
#include "inventory/Inventory.h"
#include "inventory/InventoryRecord.h"
#include "inventory/StockItem.h"

InventoryReport::InventoryReport(std::shared_ptr<Warehouse> warehouse, const std::string& date)
    : date_(date),
      totalQuantity_(0),
      warehouse_(warehouse)
{
}

void InventoryReport::generate(std::shared_ptr<Inventory> inventory) {
    inventory_ = inventory;
    items_.clear();
    totalQuantity_ = 0;
    if (!inventory_) {
        return;
    }
    for (const auto& record : inventory_->getRecords()) {
        if (record && record->getStockItem()) {
            items_.push_back(record->getStockItem());
            totalQuantity_ += record->getStockItem()->getQuantity();
        }
    }
}

int InventoryReport::totalQuantity() const {
    return totalQuantity_;
}

std::vector<std::shared_ptr<StockItem>> InventoryReport::findShortages(int threshold) const {
    std::vector<std::shared_ptr<StockItem>> result;
    for (const auto& item : items_) {
        if (item && item->getQuantity() < threshold) {
            result.push_back(item);
        }
    }
    return result;
}

std::shared_ptr<Warehouse> InventoryReport::getWarehouse() const {
    return warehouse_;
}

const std::string& InventoryReport::getDate() const {
    return date_;
}

const std::vector<std::shared_ptr<StockItem>>& InventoryReport::getItems() const {
    return items_;
}

// InventoryReport — отчёт о складе: дата, склад и список позиций.
// generate наполняет items из записей инвентаризации; findShortages ищет позиции ниже порога.
