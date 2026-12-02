#pragma once

#include <stdexcept>
#include <string>

/**
 * @brief Базовое исключение предметной области «Минимаркет».
 *
 * От него наследуются все собственные исключения проекта.
 */
class MarketException : public std::runtime_error {
public:
    explicit MarketException(const std::string& message);
    ~MarketException() override = default;
};
