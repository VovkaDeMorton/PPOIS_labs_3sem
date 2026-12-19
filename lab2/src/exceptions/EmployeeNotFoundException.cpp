#include "exceptions/EmployeeNotFoundException.h"

EmployeeNotFoundException::EmployeeNotFoundException(const std::string& employeeId)
    : MarketException("Сотрудник с идентификатором " + employeeId + " не найден")
{
}

// EmployeeNotFoundException — сотрудник не найден; принимает идентификатор.
