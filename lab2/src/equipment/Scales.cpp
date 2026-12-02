#include "equipment/Scales.h"

#include <cmath>

Scales::Scales(std::string name, std::string serialNumber, double maxWeight)
    : Equipment(name, serialNumber),
      maxWeight_(maxWeight),
      precision_(0.01)
{
}

double Scales::weigh(double rawWeight) const {
    if (precision_ <= 0.0) {
        return rawWeight;
    }
    return std::round(rawWeight / precision_) * precision_;
}

bool Scales::isOverloaded(double weight) const {
    return weight > maxWeight_;
}

double Scales::getMaxWeight() const {
    return maxWeight_;
}

void Scales::setMaxWeight(double maxWeight) {
    maxWeight_ = maxWeight;
}

double Scales::getPrecision() const {
    return precision_;
}

void Scales::setPrecision(double precision) {
    precision_ = precision;
}

// Scales : Equipment — весы: максимальная масса и точность округления.
// weigh округляет измерение до precision_, isOverloaded сравнивает с maxWeight.
// Округление измеренной массы до заданной точности.
