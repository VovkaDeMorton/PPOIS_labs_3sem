#include "finance/Shift.h"

namespace {
int toMinutes(const std::string& time) {
    std::size_t colon = time.find(':');
    if (colon == std::string::npos) {
        return 0;
    }
    int hours = std::stoi(time.substr(0, colon));
    int minutes = std::stoi(time.substr(colon + 1));
    return hours * 60 + minutes;
}
}

Shift::Shift(std::shared_ptr<Employee> employee, const std::string& start, const std::string& end)
    : start_(start),
      end_(end),
      employee_(employee)
{
}

double Shift::duration() const {
    return (toMinutes(end_) - toMinutes(start_)) / 60.0;
}

bool Shift::overlapsWith(const Shift& other) const {
    int startA = toMinutes(start_);
    int endA = toMinutes(end_);
    int startB = toMinutes(other.start_);
    int endB = toMinutes(other.end_);
    return startA < endB && startB < endA;
}

std::shared_ptr<Employee> Shift::getEmployee() const {
    return employee_;
}

const std::string& Shift::getStart() const {
    return start_;
}

const std::string& Shift::getEnd() const {
    return end_;
}

std::shared_ptr<WorkSchedule> Shift::getSchedule() const {
    return schedule_;
}

void Shift::setSchedule(std::shared_ptr<WorkSchedule> schedule) {
    schedule_ = schedule;
}

// Shift — рабочая смена: сотрудник и время начала/конца (строки "HH:MM").
// duration считает часы, overlapsWith проверяет пересечение интервалов.
// Переводит время "HH:MM" в минуты от начала суток.
