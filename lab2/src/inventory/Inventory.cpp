#include "inventory/Inventory.h"
#include "inventory/InventoryRecord.h"

#include <ctime>

namespace {
std::string currentDate() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    char buffer[11];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", local);
    return std::string(buffer);
}
}

Inventory::Inventory(std::shared_ptr<Warehouse> warehouse, std::string lastCheckDate)
    : warehouse_(warehouse),
      lastCheckDate_(lastCheckDate)
{
}

void Inventory::performCheck() {
    lastCheckDate_ = currentDate();
}

std::vector<std::shared_ptr<InventoryRecord>> Inventory::findDiscrepancies() const {
    std::vector<std::shared_ptr<InventoryRecord>> result;
    for (const auto& record : records_) {
        if (record && !record->isConsistent()) {
            result.push_back(record);
        }
    }
    return result;
}

std::shared_ptr<Warehouse> Inventory::getWarehouse() const {
    return warehouse_;
}

const std::string& Inventory::getLastCheckDate() const {
    return lastCheckDate_;
}

void Inventory::setLastCheckDate(const std::string& lastCheckDate) {
    lastCheckDate_ = lastCheckDate;
}

const std::vector<std::shared_ptr<InventoryRecord>>& Inventory::getRecords() const {
    return records_;
}

void Inventory::addRecord(std::shared_ptr<InventoryRecord> record) {
    if (record) {
        records_.push_back(record);
    }
}

// Inventory — инвентаризация склада: склад, дата проверки и записи по позициям.
// performCheck ставит дату проверки; findDiscrepancies возвращает записи с расхождением.
// Текущая дата в формате YYYY-MM-DD.
