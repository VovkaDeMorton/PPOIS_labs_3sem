#include "finance/Salary.h"

Salary::Salary(std::shared_ptr<Employee> employee, double baseAmount)
    : baseAmount_(baseAmount),
      bonus_(0.0),
      employee_(employee)
{
}

double Salary::calculateNet() const {
    return baseAmount_ * (1.0 + bonus_ / 100.0);
}

void Salary::applyBonus(double percent) {
    bonus_ = percent;
}

std::shared_ptr<Employee> Salary::getEmployee() const {
    return employee_;
}

double Salary::getBaseAmount() const {
    return baseAmount_;
}

void Salary::setBaseAmount(double baseAmount) {
    baseAmount_ = baseAmount;
}

double Salary::getBonus() const {
    return bonus_;
}

std::shared_ptr<Payroll> Salary::getPayroll() const {
    return payroll_;
}

void Salary::setPayroll(std::shared_ptr<Payroll> payroll) {
    payroll_ = payroll;
}

// Salary — начисление зарплаты: базовый оклад, надбавка в процентах и сотрудник.
// calculateNet = база * (1 + надбавка/100); applyBonus задаёт надбавку.
