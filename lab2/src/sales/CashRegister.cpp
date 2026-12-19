#include "sales/CashRegister.h"
#include "store/Store.h"

CashRegister::CashRegister(std::string id, std::shared_ptr<Store> store)
    : id_(id),
      store_(store),
      balance_(0.0),
      open_(false)
{
}

void CashRegister::open() {
    open_ = true;
}

void CashRegister::close() {
    open_ = false;
}

double CashRegister::getBalance() const {
    return balance_;
}

const std::string& CashRegister::getId() const {
    return id_;
}

std::shared_ptr<Store> CashRegister::getStore() const {
    return store_;
}

std::shared_ptr<Cashier> CashRegister::getCashier() const {
    return cashier_;
}

void CashRegister::setCashier(std::shared_ptr<Cashier> cashier) {
    cashier_ = cashier;
}

bool CashRegister::isOpen() const {
    return open_;
}

// CashRegister — кассовый аппарат: номер, магазин, кассир, баланс и флаг открытия.
// open/close переключают флаг open_; getBalance возвращает накопленный баланс кассы.
