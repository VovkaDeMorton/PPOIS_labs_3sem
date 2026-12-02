#include "inventory/StorageZone.h"
#include "inventory/StockItem.h"

StorageZone::StorageZone(std::string name, int capacity)
    : name_(name),
      capacity_(capacity)
{
}

bool StorageZone::addItem(std::shared_ptr<StockItem> item) {
    if (!item || !hasFreeSpace()) {
        return false;
    }
    items_.push_back(item);
    return true;
}

bool StorageZone::hasFreeSpace() const {
    return static_cast<int>(items_.size()) < capacity_;
}

const std::string& StorageZone::getName() const {
    return name_;
}

int StorageZone::getCapacity() const {
    return capacity_;
}

int StorageZone::getUsedSpace() const {
    return static_cast<int>(items_.size());
}

std::shared_ptr<Warehouse> StorageZone::getWarehouse() const {
    return warehouse_;
}

void StorageZone::setWarehouse(std::shared_ptr<Warehouse> warehouse) {
    warehouse_ = warehouse;
}

const std::vector<std::shared_ptr<StockItem>>& StorageZone::getItems() const {
    return items_;
}

// StorageZone — зона хранения: имя, вместимость и список позиций.
// addItem кладёт позицию, только если есть место; usedSpace = число позиций.
