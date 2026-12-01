#pragma once

#include <memory>
#include <string>

class Customer;

/**
 * @brief Банковская карта покупателя.
 */
class BankCard {
public:
    BankCard(std::string number, std::shared_ptr<Customer> holder, std::string expiryDate);
    ~BankCard() = default;

    /** @brief Проверка действительности карты. */
    bool isValid() const;
    /** @brief Маскированный номер карты. */
    std::string getMaskedNumber() const;

    const std::string& getNumber() const;
    std::shared_ptr<Customer> getHolder() const;
    const std::string& getExpiryDate() const;
    void setExpiryDate(const std::string& expiryDate);

private:
    std::string number_;
    std::shared_ptr<Customer> holder_;
    std::string expiryDate_;
};
