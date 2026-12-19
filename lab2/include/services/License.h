#pragma once

#include <memory>
#include <string>

class Store;

/**
 * @brief Лицензия магазина (например, на торговлю).
 */
class License {
public:
    License(std::string number, std::string type, const std::string& expiryDate);
    ~License() = default;

    /** @brief Действует ли лицензия на указанную дату. */
    bool isValid(const std::string& date) const;
    /** @brief Продлить лицензию до новой даты. */
    void renew(const std::string& newExpiryDate);

    const std::string& getNumber() const;
    const std::string& getType() const;
    const std::string& getExpiryDate() const;
    std::shared_ptr<Store> getStore() const;
    void setStore(std::shared_ptr<Store> store);

private:
    std::string number_;
    std::string type_;
    std::string expiryDate_;
    std::shared_ptr<Store> store_;
};
