#pragma once

#include "MarketException.h"

#include <string>

/**
 * @brief Конфликт при назначении смен.
 */
class ShiftConflictException : public MarketException {
public:
    explicit ShiftConflictException(const std::string& employeeId);
    ~ShiftConflictException() override = default;
};
