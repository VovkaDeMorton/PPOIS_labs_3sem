#include "people/Employee.h"

Employee::Employee(std::string firstName, std::string lastName,
                   std::string employeeId, std::string position)
    : Person(firstName, lastName),
      employeeId_(employeeId),
      position_(position)
{
}

std::string Employee::getPosition() const {
    return position_;
}

void Employee::promote(const std::string& newPosition) {
    position_ = newPosition;
}

std::string Employee::describe() const {
    return position_ + ": " + getFullName();
}

const std::string& Employee::getEmployeeId() const {
    return employeeId_;
}

const std::string& Employee::getHireDate() const {
    return hireDate_;
}

void Employee::setHireDate(const std::string& hireDate) {
    hireDate_ = hireDate;
}

std::shared_ptr<Store> Employee::getStore() const {
    return store_;
}

void Employee::setStore(std::shared_ptr<Store> store) {
    store_ = store;
}

// Employee : Person — сотрудник: табельный номер, должность, дата приёма, магазин.
// promote меняет должность; describe переопределён (должность + полное имя).
