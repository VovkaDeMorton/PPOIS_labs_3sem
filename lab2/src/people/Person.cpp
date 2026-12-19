#include "people/Person.h"

Person::Person(std::string firstName, std::string lastName)
    : firstName_(firstName),
      lastName_(lastName)
{
}

std::string Person::getFullName() const {
    return firstName_ + " " + lastName_;
}

std::string Person::describe() const {
    return "Человек: " + getFullName();
}

const std::string& Person::getFirstName() const {
    return firstName_;
}

void Person::setFirstName(const std::string& firstName) {
    firstName_ = firstName;
}

const std::string& Person::getLastName() const {
    return lastName_;
}

void Person::setLastName(const std::string& lastName) {
    lastName_ = lastName;
}

std::shared_ptr<Address> Person::getAddress() const {
    return address_;
}

void Person::setAddress(std::shared_ptr<Address> address) {
    address_ = address;
}

// Person — базовый человек: имя, фамилия и необязательный адрес.
// getFullName склеивает имя и фамилию; describe — виртуальное описание (переопределяют наследники).
