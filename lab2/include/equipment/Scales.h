#pragma once

#include "Equipment.h"

/**
 * @brief Весы для взвешивания товара.
 */
class Scales : public Equipment {
public:
    Scales(std::string name, std::string serialNumber, double maxWeight);
    ~Scales() override = default;

    /** @brief Взвесить товар. @return Масса в килограммах. */
    double weigh(double rawWeight) const;
    /** @brief Превышен ли предел взвешивания. */
    bool isOverloaded(double weight) const;

    double getMaxWeight() const;
    void setMaxWeight(double maxWeight);
    double getPrecision() const;
    void setPrecision(double precision);

private:
    double maxWeight_;
    double precision_;
};
