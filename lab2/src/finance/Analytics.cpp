#include "finance/Analytics.h"
#include "finance/SalesReport.h"
#include "finance/InventoryReport.h"

Analytics::Analytics(std::shared_ptr<SalesReport> salesReport,
                     std::shared_ptr<InventoryReport> inventoryReport)
    : salesReport_(salesReport),
      inventoryReport_(inventoryReport)
{
}

double Analytics::revenue() const {
    return salesReport_ ? salesReport_->calculateRevenue() : 0.0;
}

double Analytics::turnover() const {
    if (!inventoryReport_) {
        return 0.0;
    }
    int stock = inventoryReport_->totalQuantity();
    if (stock <= 0) {
        return 0.0;
    }
    return revenue() / static_cast<double>(stock);
}

std::string Analytics::summarize() const {
    return "Период: " + period_ +
           ", выручка: " + std::to_string(revenue()) +
           ", оборачиваемость: " + std::to_string(turnover());
}

std::shared_ptr<SalesReport> Analytics::getSalesReport() const {
    return salesReport_;
}

std::shared_ptr<InventoryReport> Analytics::getInventoryReport() const {
    return inventoryReport_;
}

const std::string& Analytics::getPeriod() const {
    return period_;
}

void Analytics::setPeriod(const std::string& period) {
    period_ = period;
}

// Analytics — сводная аналитика по отчётам продаж и склада.
// revenue берёт выручку из SalesReport, turnover = выручка/запас, summarize — текстовая сводка.
