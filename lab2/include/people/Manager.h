#pragma once

#include "Employee.h"

#include <memory>
#include <string>
#include <vector>

class Store;

/**
 * @brief Менеджер: управляет подчинёнными и согласует скидки.
 */
class Manager : public Employee {
public:
    Manager(std::string firstName, std::string lastName,
            std::string employeeId, std::string department);
    ~Manager() override = default;

    /** @brief Добавить подчинённого сотрудника. */
    void addSubordinate(std::shared_ptr<Employee> employee);
    /** @brief Согласовать скидку. @return true, если скидка допустима. */
    bool approveDiscount(double percent) const;

    const std::string& getDepartment() const;
    const std::vector<std::shared_ptr<Employee>>& getSubordinates() const;
    std::shared_ptr<Store> getStore() const;
    void setStore(std::shared_ptr<Store> store);

private:
    std::string department_;
    std::vector<std::shared_ptr<Employee>> subordinates_;
    std::shared_ptr<Store> store_;
};
