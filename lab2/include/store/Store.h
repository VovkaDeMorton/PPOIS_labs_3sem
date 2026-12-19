#pragma once

#include <memory>
#include <string>
#include <vector>

class Address;
class CashRegister;
class Employee;
class Product;
class Warehouse;

/**
 * @brief Магазин — центральный объект предметной области.
 */
class Store {
public:
    Store(std::string name, std::shared_ptr<Address> address);
    ~Store() = default;

    /** @brief Добавить товар в ассортимент. */
    void addProduct(std::shared_ptr<Product> product);
    /** @brief Принять сотрудника на работу. */
    void addEmployee(std::shared_ptr<Employee> employee);
    /** @brief Найти товар по штрихкоду. */
    std::shared_ptr<Product> findProductByBarcode(const std::string& barcode) const;

    const std::string& getName() const;
    std::shared_ptr<Address> getAddress() const;
    void setAddress(std::shared_ptr<Address> address);
    const std::vector<std::shared_ptr<Product>>& getProducts() const;
    const std::vector<std::shared_ptr<Employee>>& getEmployees() const;
    const std::vector<std::shared_ptr<CashRegister>>& getCashRegisters() const;
    void addCashRegister(std::shared_ptr<CashRegister> cashRegister);
    std::shared_ptr<Warehouse> getWarehouse() const;
    void setWarehouse(std::shared_ptr<Warehouse> warehouse);

private:
    std::string name_;
    std::shared_ptr<Address> address_;
    std::vector<std::shared_ptr<Product>> products_;
    std::vector<std::shared_ptr<Employee>> employees_;
    std::vector<std::shared_ptr<CashRegister>> cashRegisters_;
    std::shared_ptr<Warehouse> warehouse_;
};
