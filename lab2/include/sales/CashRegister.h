#pragma once

#include <memory>
#include <string>

class Cashier;
class Store;

/**
 * @brief Кассовый аппарат.
 */
class CashRegister {
public:
    CashRegister(std::string id, std::shared_ptr<Store> store);
    ~CashRegister() = default;

    /** @brief Открыть кассу. */
    void open();
    /** @brief Закрыть кассу. */
    void close();
    /** @brief Текущий баланс кассы. */
    double getBalance() const;

    const std::string& getId() const;
    std::shared_ptr<Store> getStore() const;
    std::shared_ptr<Cashier> getCashier() const;
    void setCashier(std::shared_ptr<Cashier> cashier);
    bool isOpen() const;

private:
    std::string id_;
    std::shared_ptr<Store> store_;
    std::shared_ptr<Cashier> cashier_;
    double balance_;
    bool open_;
};
