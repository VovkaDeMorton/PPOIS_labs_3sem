#pragma once

#include <memory>
#include <string>

class Barcode;
class Price;
class ProductCategory;
class Supplier;

/**
 * @brief Товар магазина.
 */
class Product {
public:
    Product(std::string name, std::shared_ptr<Barcode> barcode,
            std::shared_ptr<ProductCategory> category);
    ~Product() = default;

    /** @brief Итоговая цена с учётом скидки. */
    double getFinalPrice() const;
    /** @brief Применить скидку к товару. */
    void applyDiscount(double percent);
    /** @brief Доступен ли товар к продаже. */
    bool isAvailable() const;

    const std::string& getName() const;
    void setName(const std::string& name);
    std::shared_ptr<Barcode> getBarcode() const;
    void setBarcode(std::shared_ptr<Barcode> barcode);
    std::shared_ptr<ProductCategory> getCategory() const;
    void setCategory(std::shared_ptr<ProductCategory> category);
    std::shared_ptr<Supplier> getSupplier() const;
    void setSupplier(std::shared_ptr<Supplier> supplier);
    std::shared_ptr<Price> getPrice() const;
    void setPrice(std::shared_ptr<Price> price);

private:
    std::string name_;
    std::shared_ptr<Barcode> barcode_;
    std::shared_ptr<ProductCategory> category_;
    std::shared_ptr<Supplier> supplier_;
    std::shared_ptr<Price> price_;
};
