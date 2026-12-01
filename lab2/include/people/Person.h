#pragma once

#include <memory>
#include <string>

class Address;

/**
 * @brief Базовый класс человека (сотрудник, поставщик, покупатель).
 */
class Person {
public:
    Person(std::string firstName, std::string lastName);
    virtual ~Person() = default;

    /** @brief Полное имя (имя + фамилия). */
    std::string getFullName() const;
    /** @brief Краткое текстовое описание человека. */
    virtual std::string describe() const;

    const std::string& getFirstName() const;
    void setFirstName(const std::string& firstName);
    const std::string& getLastName() const;
    void setLastName(const std::string& lastName);
    std::shared_ptr<Address> getAddress() const;
    void setAddress(std::shared_ptr<Address> address);

private:
    std::string firstName_;
    std::string lastName_;
    std::shared_ptr<Address> address_;
};
