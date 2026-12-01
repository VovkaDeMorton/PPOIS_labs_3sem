#pragma once

#include <string>

/**
 * @brief Почтовый адрес.
 */
class Address {
public:
    Address(std::string city, std::string street, std::string building);
    ~Address() = default;

    /** @brief Адрес одной строкой. */
    std::string getFullAddress() const;
    /** @brief Проверка корректности адреса. */
    bool isValid() const;

    const std::string& getCity() const;
    void setCity(const std::string& city);
    const std::string& getStreet() const;
    void setStreet(const std::string& street);
    const std::string& getBuilding() const;
    void setBuilding(const std::string& building);

private:
    std::string city_;
    std::string street_;
    std::string building_;
};
