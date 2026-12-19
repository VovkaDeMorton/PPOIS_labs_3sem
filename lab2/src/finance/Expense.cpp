#include "finance/Expense.h"

Expense::Expense(std::string description, double amount, std::string category)
    : description_(description),
      amount_(amount),
      category_(category)
{
}

bool Expense::isValid() const {
    return amount_ >= 0.0;
}

std::string Expense::summarize() const {
    return "[" + category_ + "] " + description_ + ": " + std::to_string(amount_);
}

const std::string& Expense::getDescription() const {
    return description_;
}

double Expense::getAmount() const {
    return amount_;
}

void Expense::setAmount(double amount) {
    amount_ = amount;
}

const std::string& Expense::getCategory() const {
    return category_;
}

void Expense::setCategory(const std::string& category) {
    category_ = category;
}

std::shared_ptr<Store> Expense::getStore() const {
    return store_;
}

void Expense::setStore(std::shared_ptr<Store> store) {
    store_ = store;
}

// Expense — статья расходов: описание, сумма и категория.
// isValid проверяет, что сумма неотрицательна; summarize даёт краткую строку.
