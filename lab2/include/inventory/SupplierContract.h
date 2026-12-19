#pragma once

#include <memory>
#include <string>

class Store;
class Supplier;

/**
 * @brief Договор с поставщиком.
 */
class SupplierContract {
public:
    SupplierContract(std::shared_ptr<Supplier> supplier, std::shared_ptr<Store> store,
                     std::string expiryDate);
    ~SupplierContract() = default;

    /** @brief Истёк ли договор. */
    bool isExpired() const;
    /** @brief Продлить договор до новой даты. */
    void renew(const std::string& newExpiryDate);

    std::shared_ptr<Supplier> getSupplier() const;
    std::shared_ptr<Store> getStore() const;
    const std::string& getExpiryDate() const;

private:
    std::shared_ptr<Supplier> supplier_;
    std::shared_ptr<Store> store_;
    std::string expiryDate_;
};
