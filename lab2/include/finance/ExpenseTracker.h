#pragma once

#include <memory>
#include <string>
#include <vector>

class Expense;

/**
 * @brief Учёт расходов магазина.
 */
class ExpenseTracker {
public:
    ExpenseTracker();
    ~ExpenseTracker() = default;

    /** @brief Добавить расход. */
    void addExpense(std::shared_ptr<Expense> expense);
    /** @brief Суммарные расходы. */
    double getTotal() const;
    /** @brief Расходы заданной категории. */
    std::vector<std::shared_ptr<Expense>> filterByCategory(const std::string& category) const;

    const std::vector<std::shared_ptr<Expense>>& getExpenses() const;

private:
    double total_;
    std::vector<std::shared_ptr<Expense>> expenses_;
};
