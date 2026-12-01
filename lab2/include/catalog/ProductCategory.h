#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class Product;

/**
 * @brief Категория товаров.
 */
class ProductCategory {
public:
    ProductCategory(std::string name, std::string description);
    ~ProductCategory() = default;

    /** @brief Добавить товар в категорию. */
    void addProduct(std::shared_ptr<Product> product);
    /** @brief Убрать товар из категории по названию. */
    void removeProduct(const std::string& productName);
    /** @brief Число товаров в категории. */
    std::size_t countProducts() const;

    const std::string& getName() const;
    const std::string& getDescription() const;
    void setDescription(const std::string& description);
    const std::vector<std::shared_ptr<Product>>& getProducts() const;

private:
    std::string name_;
    std::string description_;
    std::vector<std::shared_ptr<Product>> products_;
};
