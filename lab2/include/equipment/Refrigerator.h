#pragma once

#include "Equipment.h"

#include <memory>
#include <vector>

class Product;

/**
 * @brief Холодильник для хранения товаров.
 */
class Refrigerator : public Equipment {
public:
    Refrigerator(std::string name, std::string serialNumber, double temperature);
    ~Refrigerator() override = default;

    /** @brief Установить температуру. @return true, если значение допустимо. */
    bool setTemperature(double temperature);
    /** @brief Безопасна ли текущая температура для хранения товаров. */
    bool isTemperatureSafe() const;

    double getTemperature() const;
    int getCapacity() const;
    void setCapacity(int capacity);
    void addProduct(std::shared_ptr<Product> product);
    const std::vector<std::shared_ptr<Product>>& getProducts() const;

private:
    double temperature_;
    int capacity_;
    std::vector<std::shared_ptr<Product>> products_;
};
