#pragma once

#include <memory>
#include <string>

class Employee;
class WorkSchedule;

/**
 * @brief Рабочая смена сотрудника.
 */
class Shift {
public:
    Shift(std::shared_ptr<Employee> employee, const std::string& start, const std::string& end);
    ~Shift() = default;

    /** @brief Длительность смены в часах. */
    double duration() const;
    /** @brief Пересекается ли смена с другой сменой. */
    bool overlapsWith(const Shift& other) const;

    std::shared_ptr<Employee> getEmployee() const;
    const std::string& getStart() const;
    const std::string& getEnd() const;
    std::shared_ptr<WorkSchedule> getSchedule() const;
    void setSchedule(std::shared_ptr<WorkSchedule> schedule);

private:
    std::string start_;
    std::string end_;
    std::shared_ptr<Employee> employee_;
    std::shared_ptr<WorkSchedule> schedule_;
};
