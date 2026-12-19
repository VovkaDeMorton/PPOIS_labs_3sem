#pragma once

#include <memory>
#include <string>

class Customer;
class Employee;

/**
 * @brief Уведомление пользователю системы.
 */
class Notification {
public:
    Notification(std::string message, std::string type);
    ~Notification() = default;

    /** @brief Отправить уведомление получателю. @return true, если отправлено. */
    bool send();
    /** @brief Пометить уведомление прочитанным. */
    void markAsRead();

    const std::string& getMessage() const;
    const std::string& getType() const;
    bool isRead() const;
    std::shared_ptr<Customer> getCustomer() const;
    void setCustomer(std::shared_ptr<Customer> customer);
    std::shared_ptr<Employee> getEmployee() const;
    void setEmployee(std::shared_ptr<Employee> employee);

private:
    std::string message_;
    std::string type_;
    bool read_;
    std::shared_ptr<Customer> customer_;
    std::shared_ptr<Employee> employee_;
};
