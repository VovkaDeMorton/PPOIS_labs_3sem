#pragma once

#include <memory>
#include <string>

class InventoryReport;
class SalesReport;

/**
 * @brief Аналитика по отчётам продаж и склада.
 */
class Analytics {
public:
    Analytics(std::shared_ptr<SalesReport> salesReport,
              std::shared_ptr<InventoryReport> inventoryReport);
    ~Analytics() = default;

    /** @brief Выручка за период. */
    double revenue() const;
    /** @brief Оборачиваемость товара (продажи к запасу). */
    double turnover() const;
    /** @brief Текстовое резюме показателей. */
    std::string summarize() const;

    std::shared_ptr<SalesReport> getSalesReport() const;
    std::shared_ptr<InventoryReport> getInventoryReport() const;
    const std::string& getPeriod() const;
    void setPeriod(const std::string& period);

private:
    std::shared_ptr<SalesReport> salesReport_;
    std::shared_ptr<InventoryReport> inventoryReport_;
    std::string period_;
};
