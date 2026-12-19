#pragma once

#include "Person.h"

#include <memory>
#include <string>

class Store;

/**
 * @brief Сотрудник магазина (базовый класс для должностей).
 */
class Employee : public Person {
public:
    Employee(std::string firstName, std::string lastName,
             std::string employeeId, std::string position);
    ~Employee() override = default;

    /** @brief Текущая должность сотрудника. */
    std::string getPosition() const;
    /** @brief Повышение в должности. */
    void promote(const std::string& newPosition);
    /** @brief Текстовое описание сотрудника. */
    std::string describe() const override;

    const std::string& getEmployeeId() const;
    const std::string& getHireDate() const;
    void setHireDate(const std::string& hireDate);
    std::shared_ptr<Store> getStore() const;
    void setStore(std::shared_ptr<Store> store);

private:
    std::string employeeId_;
    std::string position_;
    std::string hireDate_;
    std::shared_ptr<Store> store_;
};
