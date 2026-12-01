#pragma once

#include <string>

/**
 * @brief Способ оплаты (базовый класс).
 */
class PaymentMethod {
public:
    PaymentMethod(std::string name, bool requiresAuthorization);
    virtual ~PaymentMethod() = default;

    /** @brief Авторизация способа оплаты. */
    virtual bool authorize();
    /** @brief Описание способа оплаты. */
    virtual std::string describe() const;

    const std::string& getName() const;
    bool requiresAuthorization() const;

protected:
    std::string name_;
    bool requiresAuthorization_;
};
