#include "finance/WorkSchedule.h"
#include "finance/Shift.h"

WorkSchedule::WorkSchedule(const std::string& weekStart)
    : weekStart_(weekStart)
{
}

void WorkSchedule::addShift(std::shared_ptr<Shift> shift) {
    if (shift) {
        shifts_.push_back(shift);
    }
}

std::vector<std::shared_ptr<Shift>> WorkSchedule::shiftsFor(std::shared_ptr<Employee> employee) const {
    std::vector<std::shared_ptr<Shift>> result;
    for (const auto& s : shifts_) {
        if (s && s->getEmployee() == employee) {
            result.push_back(s);
        }
    }
    return result;
}

const std::string& WorkSchedule::getWeekStart() const {
    return weekStart_;
}

const std::vector<std::shared_ptr<Shift>>& WorkSchedule::getShifts() const {
    return shifts_;
}

// WorkSchedule — график работы: неделя, список смен и список сотрудников.
// addShift добавляет смену, shiftsFor выбирает смены конкретного сотрудника.
