#include "store/Store.h"
#include "store/Address.h"
#include "catalog/Product.h"
#include "catalog/Barcode.h"
#include "people/Employee.h"
#include "sales/CashRegister.h"
#include "inventory/Warehouse.h"

Store::Store(std::string name, std::shared_ptr<Address> address)
    : name_(name),
      address_(address)
{
}

void Store::addProduct(std::shared_ptr<Product> product) {
    if (product) {
        products_.push_back(product);
    }
}

void Store::addEmployee(std::shared_ptr<Employee> employee) {
    if (employee) {
        employees_.push_back(employee);
    }
}

std::shared_ptr<Product> Store::findProductByBarcode(const std::string& barcode) const {
    for (const auto& product : products_) {
        if (product && product->getBarcode() && product->getBarcode()->getCode() == barcode) {
            return product;
        }
    }
    return nullptr;
}

const std::string& Store::getName() const {
    return name_;
}

std::shared_ptr<Address> Store::getAddress() const {
    return address_;
}

void Store::setAddress(std::shared_ptr<Address> address) {
    address_ = address;
}

const std::vector<std::shared_ptr<Product>>& Store::getProducts() const {
    return products_;
}

const std::vector<std::shared_ptr<Employee>>& Store::getEmployees() const {
    return employees_;
}

const std::vector<std::shared_ptr<CashRegister>>& Store::getCashRegisters() const {
    return cashRegisters_;
}

void Store::addCashRegister(std::shared_ptr<CashRegister> cashRegister) {
    if (cashRegister) {
        cashRegisters_.push_back(cashRegister);
    }
}

std::shared_ptr<Warehouse> Store::getWarehouse() const {
    return warehouse_;
}

void Store::setWarehouse(std::shared_ptr<Warehouse> warehouse) {
    warehouse_ = warehouse;
}

// Store — центральный объект: название, адрес, ассортимент, сотрудники, кассы и склад.
// addProduct/addEmployee/addCashRegister наполняют списки; findProductByBarcode ищет товар по коду штрихкода.
