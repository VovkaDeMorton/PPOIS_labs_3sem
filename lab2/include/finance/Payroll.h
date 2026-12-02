#pragma once

#include <memory>
#include <string>
#include <vector>

class Salary;

/**
 * @brief Расчётная ведомость за период.
 */
class Payroll {
public:
    Payroll(const std::string& period);
    ~Payroll() = default;

    /** @brief Добавить начисление зарплаты. */
    void addSalary(std::shared_ptr<Salary> salary);
    /** @brief Итоговая сумма к выплате. */
    double calculateTotal() const;

    const std::string& getPeriod() const;
    const std::vector<std::shared_ptr<Salary>>& getSalaries() const;

private:
    std::string period_;
    double total_;
    std::vector<std::shared_ptr<Salary>> salaries_;
};
