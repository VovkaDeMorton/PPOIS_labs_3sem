#pragma once

#include "MarketException.h"

#include <string>

/**
 * @brief Сотрудник не найден.
 */
class EmployeeNotFoundException : public MarketException {
public:
    explicit EmployeeNotFoundException(const std::string& employeeId);
    ~EmployeeNotFoundException() override = default;
};
