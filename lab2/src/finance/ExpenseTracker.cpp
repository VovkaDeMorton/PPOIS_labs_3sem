#include "finance/ExpenseTracker.h"
#include "finance/Expense.h"

ExpenseTracker::ExpenseTracker()
    : total_(0.0)
{
}

void ExpenseTracker::addExpense(std::shared_ptr<Expense> expense) {
    if (expense) {
        expenses_.push_back(expense);
        total_ += expense->getAmount();
    }
}

double ExpenseTracker::getTotal() const {
    return total_;
}

std::vector<std::shared_ptr<Expense>> ExpenseTracker::filterByCategory(const std::string& category) const {
    std::vector<std::shared_ptr<Expense>> result;
    for (const auto& e : expenses_) {
        if (e && e->getCategory() == category) {
            result.push_back(e);
        }
    }
    return result;
}

const std::vector<std::shared_ptr<Expense>>& ExpenseTracker::getExpenses() const {
    return expenses_;
}

// ExpenseTracker — учёт расходов: список расходов и их сумма.
// addExpense копит сумму, filterByCategory отбирает расходы по категории.
