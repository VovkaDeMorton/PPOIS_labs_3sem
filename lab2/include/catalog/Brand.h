#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class Product;

/**
 * @brief Бренд (торговая марка).
 */
class Brand {
public:
    Brand(std::string name, std::string country);
    ~Brand() = default;

    /** @brief Добавить товар бренда. */
    void addProduct(std::shared_ptr<Product> product);
    /** @brief Число товаров бренда. */
    std::size_t getProductCount() const;

    const std::string& getName() const;
    const std::string& getCountry() const;
    void setCountry(const std::string& country);
    const std::vector<std::shared_ptr<Product>>& getProducts() const;

private:
    std::string name_;
    std::string country_;
    std::vector<std::shared_ptr<Product>> products_;
};
