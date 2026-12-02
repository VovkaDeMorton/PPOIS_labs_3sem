#pragma once

#include <memory>

class Employee;
class Payroll;

/**
 * @brief Начисление зарплаты сотруднику.
 */
class Salary {
public:
    Salary(std::shared_ptr<Employee> employee, double baseAmount);
    ~Salary() = default;

    /** @brief Итоговая сумма с учётом надбавки. */
    double calculateNet() const;
    /** @brief Применить надбавку в процентах. */
    void applyBonus(double percent);

    std::shared_ptr<Employee> getEmployee() const;
    double getBaseAmount() const;
    void setBaseAmount(double baseAmount);
    double getBonus() const;
    std::shared_ptr<Payroll> getPayroll() const;
    void setPayroll(std::shared_ptr<Payroll> payroll);

private:
    double baseAmount_;
    double bonus_;
    std::shared_ptr<Employee> employee_;
    std::shared_ptr<Payroll> payroll_;
};
