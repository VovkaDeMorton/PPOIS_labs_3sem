#include "people/Manager.h"

Manager::Manager(std::string firstName, std::string lastName,
                 std::string employeeId, std::string department)
    : Employee(firstName, lastName, employeeId, "Менеджер"),
      department_(department)
{
}

void Manager::addSubordinate(std::shared_ptr<Employee> employee) {
    if (employee) {
        subordinates_.push_back(employee);
    }
}

bool Manager::approveDiscount(double percent) const {
    return percent >= 0.0 && percent <= 20.0;
}

const std::string& Manager::getDepartment() const {
    return department_;
}

const std::vector<std::shared_ptr<Employee>>& Manager::getSubordinates() const {
    return subordinates_;
}

std::shared_ptr<Store> Manager::getStore() const {
    return store_;
}

void Manager::setStore(std::shared_ptr<Store> store) {
    store_ = store;
}

// Manager : Employee — менеджер: отдел и список подчинённых.
// addSubordinate добавляет подчинённого; approveDiscount согласует скидку (порог 20%).
