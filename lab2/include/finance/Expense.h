#pragma once

#include <memory>
#include <string>

class Store;

/**
 * @brief Статья расходов магазина.
 */
class Expense {
public:
    Expense(std::string description, double amount, std::string category);
    ~Expense() = default;

    /** @brief Корректна ли сумма расхода. */
    bool isValid() const;
    /** @brief Краткое описание расхода. */
    std::string summarize() const;

    const std::string& getDescription() const;
    double getAmount() const;
    void setAmount(double amount);
    const std::string& getCategory() const;
    void setCategory(const std::string& category);
    std::shared_ptr<Store> getStore() const;
    void setStore(std::shared_ptr<Store> store);

private:
    std::string description_;
    double amount_;
    std::string category_;
    std::shared_ptr<Store> store_;
};
