#include "exceptions/ShiftConflictException.h"

ShiftConflictException::ShiftConflictException(const std::string& employeeId)
    : MarketException("Конфликт смен для сотрудника " + employeeId)
{
}

// ShiftConflictException — конфликт смен; принимает идентификатор сотрудника.
