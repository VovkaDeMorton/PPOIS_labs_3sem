#pragma once

#include <memory>
#include <string>
#include <vector>

class Receipt;
class Store;

/**
 * @brief Отчёт по продажам за период.
 */
class SalesReport {
public:
    SalesReport(std::shared_ptr<Store> store, const std::string& period);
    ~SalesReport() = default;

    /** @brief Добавить чек в отчёт. */
    void addReceipt(std::shared_ptr<Receipt> receipt);
    /** @brief Итоговая выручка за период. */
    double calculateRevenue() const;
    /** @brief Средний чек. */
    double averageCheck() const;

    std::shared_ptr<Store> getStore() const;
    const std::string& getPeriod() const;
    const std::vector<std::shared_ptr<Receipt>>& getReceipts() const;

private:
    std::string period_;
    double revenue_;
    std::vector<std::shared_ptr<Receipt>> receipts_;
    std::shared_ptr<Store> store_;
};
