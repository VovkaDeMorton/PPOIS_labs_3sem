#include "inventory/InventoryRecord.h"
#include "inventory/StockItem.h"

InventoryRecord::InventoryRecord(std::shared_ptr<StockItem> stockItem, int expectedQuantity,
                                 int actualQuantity)
    : stockItem_(stockItem),
      expectedQuantity_(expectedQuantity),
      actualQuantity_(actualQuantity)
{
}

int InventoryRecord::getDiscrepancy() const {
    return actualQuantity_ - expectedQuantity_;
}

bool InventoryRecord::isConsistent() const {
    return getDiscrepancy() == 0;
}

std::shared_ptr<StockItem> InventoryRecord::getStockItem() const {
    return stockItem_;
}

int InventoryRecord::getExpectedQuantity() const {
    return expectedQuantity_;
}

int InventoryRecord::getActualQuantity() const {
    return actualQuantity_;
}

void InventoryRecord::setActualQuantity(int actualQuantity) {
    actualQuantity_ = actualQuantity;
}

std::shared_ptr<Inventory> InventoryRecord::getInventory() const {
    return inventory_;
}

void InventoryRecord::setInventory(std::shared_ptr<Inventory> inventory) {
    inventory_ = inventory;
}

// InventoryRecord — запись инвентаризации: позиция, ожидаемое и фактическое количество.
// getDiscrepancy = факт - ожидание; isConsistent — расхождение равно нулю.
