#pragma once

#include <memory>
#include <string>
#include <vector>

class Address;
class Product;

/**
 * @brief Поставщик товаров.
 */
class Supplier {
public:
    Supplier(std::string companyName, std::shared_ptr<Address> address);
    ~Supplier() = default;

    /** @brief Добавить поставляемый товар. */
    void addProduct(std::shared_ptr<Product> product);
    /** @brief Оформить поставку товара. */
    void deliver(std::shared_ptr<Product> product, int quantity);

    const std::string& getCompanyName() const;
    std::shared_ptr<Address> getAddress() const;
    void setAddress(std::shared_ptr<Address> address);
    const std::vector<std::shared_ptr<Product>>& getSuppliedProducts() const;

private:
    std::string companyName_;
    std::shared_ptr<Address> address_;
    std::vector<std::shared_ptr<Product>> suppliedProducts_;
};
