#pragma once

#include <memory>
#include <string>

class CashRegister;
class Payment;

/**
 * @brief Транзакция по платежу.
 */
class Transaction {
public:
    Transaction(std::shared_ptr<Payment> payment, std::shared_ptr<CashRegister> cashRegister,
                std::string timestamp);
    ~Transaction() = default;

    /** @brief Зафиксировать транзакцию. */
    void commit();
    /** @brief Откатить транзакцию. */
    void rollback();

    std::shared_ptr<Payment> getPayment() const;
    std::shared_ptr<CashRegister> getRegister() const;
    const std::string& getTimestamp() const;
    bool isCommitted() const;

private:
    std::shared_ptr<Payment> payment_;
    std::shared_ptr<CashRegister> register_;
    std::string timestamp_;
    bool committed_;
};
