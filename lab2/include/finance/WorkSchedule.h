#pragma once

#include <memory>
#include <string>
#include <vector>

class Employee;
class Shift;

/**
 * @brief График работы сотрудников.
 */
class WorkSchedule {
public:
    WorkSchedule(const std::string& weekStart);
    ~WorkSchedule() = default;

    /** @brief Добавить смену в график. */
    void addShift(std::shared_ptr<Shift> shift);
    /** @brief Смены заданного сотрудника. */
    std::vector<std::shared_ptr<Shift>> shiftsFor(std::shared_ptr<Employee> employee) const;

    const std::string& getWeekStart() const;
    const std::vector<std::shared_ptr<Shift>>& getShifts() const;

private:
    std::string weekStart_;
    std::vector<std::shared_ptr<Shift>> shifts_;
    std::vector<std::shared_ptr<Employee>> employees_;
};
