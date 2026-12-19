#include "finance/Payroll.h"
#include "finance/Salary.h"

Payroll::Payroll(const std::string& period)
    : period_(period),
      total_(0.0)
{
}

void Payroll::addSalary(std::shared_ptr<Salary> salary) {
    if (salary) {
        salaries_.push_back(salary);
        total_ += salary->calculateNet();
    }
}

double Payroll::calculateTotal() const {
    return total_;
}

const std::string& Payroll::getPeriod() const {
    return period_;
}

const std::vector<std::shared_ptr<Salary>>& Payroll::getSalaries() const {
    return salaries_;
}

// Payroll — расчётная ведомость за период: период и список начислений.
// addSalary копит сумму, calculateTotal отдаёт итог к выплате.
