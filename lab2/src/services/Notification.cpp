#include "services/Notification.h"

Notification::Notification(std::string message, std::string type)
    : message_(message),
      type_(type),
      read_(false)
{
}

bool Notification::send() {
    if (type_.empty()) {
        return false;
    }
    return customer_ != nullptr || employee_ != nullptr;
}

void Notification::markAsRead() {
    read_ = true;
}

const std::string& Notification::getMessage() const {
    return message_;
}

const std::string& Notification::getType() const {
    return type_;
}

bool Notification::isRead() const {
    return read_;
}

std::shared_ptr<Customer> Notification::getCustomer() const {
    return customer_;
}

void Notification::setCustomer(std::shared_ptr<Customer> customer) {
    customer_ = customer;
}

std::shared_ptr<Employee> Notification::getEmployee() const {
    return employee_;
}

void Notification::setEmployee(std::shared_ptr<Employee> employee) {
    employee_ = employee;
}

// Notification — уведомление: текст, тип, флаг «прочитано» и получатель (покупатель или сотрудник).
// send отправляет уведомление, только если задан тип и получатель; markAsRead помечает прочитанным.
