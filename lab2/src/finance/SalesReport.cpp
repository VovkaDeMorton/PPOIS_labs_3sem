#include "finance/SalesReport.h"
#include "sales/Receipt.h"

SalesReport::SalesReport(std::shared_ptr<Store> store, const std::string& period)
    : period_(period),
      revenue_(0.0),
      store_(store)
{
}

void SalesReport::addReceipt(std::shared_ptr<Receipt> receipt) {
    if (receipt) {
        receipts_.push_back(receipt);
        revenue_ += receipt->calculateTotal();
    }
}

double SalesReport::calculateRevenue() const {
    return revenue_;
}

double SalesReport::averageCheck() const {
    if (receipts_.empty()) {
        return 0.0;
    }
    return revenue_ / static_cast<double>(receipts_.size());
}

std::shared_ptr<Store> SalesReport::getStore() const {
    return store_;
}

const std::string& SalesReport::getPeriod() const {
    return period_;
}

const std::vector<std::shared_ptr<Receipt>>& SalesReport::getReceipts() const {
    return receipts_;
}

// SalesReport — отчёт по продажам за период: магазин, период и список чеков.
// calculateRevenue отдаёт накопленную выручку, averageCheck делит её на число чеков.
