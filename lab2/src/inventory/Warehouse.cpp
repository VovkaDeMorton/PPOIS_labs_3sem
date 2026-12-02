#include "inventory/Warehouse.h"
#include "inventory/StockItem.h"
#include "catalog/Product.h"

Warehouse::Warehouse(std::shared_ptr<Address> address, int capacity)
    : address_(address),
      capacity_(capacity)
{
}

void Warehouse::addZone(std::shared_ptr<StorageZone> zone) {
    if (zone) {
        zones_.push_back(zone);
    }
}

bool Warehouse::addStock(std::shared_ptr<StockItem> item) {
    if (!item || static_cast<int>(stock_.size()) >= capacity_) {
        return false;
    }
    stock_.push_back(item);
    return true;
}

bool Warehouse::reserveStock(std::shared_ptr<Product> product, int quantity) {
    if (!product || quantity <= 0) {
        return false;
    }
    for (const auto& item : stock_) {
        if (item && item->getProduct() && item->getProduct()->getName() == product->getName()) {
            if (item->getQuantity() >= quantity) {
                item->decrease(quantity);
                return true;
            }
            return false;
        }
    }
    return false;
}

int Warehouse::getTotalQuantity() const {
    int total = 0;
    for (const auto& item : stock_) {
        if (item) {
            total += item->getQuantity();
        }
    }
    return total;
}

std::shared_ptr<Address> Warehouse::getAddress() const {
    return address_;
}

void Warehouse::setAddress(std::shared_ptr<Address> address) {
    address_ = address;
}

int Warehouse::getCapacity() const {
    return capacity_;
}

const std::vector<std::shared_ptr<StorageZone>>& Warehouse::getZones() const {
    return zones_;
}

const std::vector<std::shared_ptr<StockItem>>& Warehouse::getStock() const {
    return stock_;
}

// Warehouse — склад: адрес, вместимость, зоны хранения и позиции товара.
// addStock кладёт позицию, если есть место; reserveStock списывает количество, getTotalQuantity суммирует остатки.
