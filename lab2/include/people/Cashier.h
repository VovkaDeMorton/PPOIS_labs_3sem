#pragma once

#include "Employee.h"

#include <memory>

class CashRegister;
class Payment;

/**
 * @brief Кассир: открывает смену и обрабатывает оплаты.
 */
class Cashier : public Employee {
public:
    Cashier(std::string firstName, std::string lastName, std::string employeeId);
    ~Cashier() override = default;

    /** @brief Открыть смену. */
    void openShift();
    /** @brief Закрыть смену. */
    void closeShift();
    /** @brief Обработать оплату. @return true, если оплата прошла. */
    bool processPayment(std::shared_ptr<Payment> payment);

    bool isShiftActive() const;
    std::shared_ptr<CashRegister> getCashRegister() const;
    void setCashRegister(std::shared_ptr<CashRegister> cashRegister);
    double getTotalProcessed() const;

private:
    std::shared_ptr<CashRegister> cashRegister_;
    bool shiftActive_;
    double totalProcessed_;
};
