#include "equipment/Refrigerator.h"

namespace {
const double kMinTemperature = -25.0;
const double kMaxTemperature = 8.0;
}

Refrigerator::Refrigerator(std::string name, std::string serialNumber, double temperature)
    : Equipment(name, serialNumber),
      temperature_(temperature),
      capacity_(0)
{
}

bool Refrigerator::setTemperature(double temperature) {
    if (temperature < kMinTemperature || temperature > kMaxTemperature) {
        return false;
    }
    temperature_ = temperature;
    return true;
}

bool Refrigerator::isTemperatureSafe() const {
    return temperature_ >= kMinTemperature && temperature_ <= kMaxTemperature;
}

double Refrigerator::getTemperature() const {
    return temperature_;
}

int Refrigerator::getCapacity() const {
    return capacity_;
}

void Refrigerator::setCapacity(int capacity) {
    capacity_ = capacity;
}

void Refrigerator::addProduct(std::shared_ptr<Product> product) {
    if (product) {
        products_.push_back(product);
    }
}

const std::vector<std::shared_ptr<Product>>& Refrigerator::getProducts() const {
    return products_;
}

// Refrigerator : Equipment — холодильник: температура, вместимость и товары.
// setTemperature принимает значение только в диапазоне [-25;8] °C, addProduct кладёт товар.
// Допустимый диапазон температур хранения для холодильника витрины.
