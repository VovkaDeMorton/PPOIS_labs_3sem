#pragma once

#include "Manager.h"

#include <memory>
#include <vector>

class SalesReport;
class Store;

/**
 * @brief Директор магазина: бюджет и анализ отчётности.
 */
class StoreDirector : public Manager {
public:
    StoreDirector(std::string firstName, std::string lastName, std::string employeeId);
    ~StoreDirector() override = default;

    /** @brief Установить бюджет магазина. */
    void setBudget(double budget);
    /** @brief Проанализировать отчёт о продажах. */
    void reviewSalesReport(std::shared_ptr<SalesReport> report);

    double getBudget() const;
    std::shared_ptr<Store> getStore() const;
    void setStore(std::shared_ptr<Store> store);

private:
    double budget_;
    std::vector<std::shared_ptr<SalesReport>> reports_;
    std::shared_ptr<Store> store_;
};
