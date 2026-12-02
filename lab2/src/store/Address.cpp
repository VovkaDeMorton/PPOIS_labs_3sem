#include "store/Address.h"

Address::Address(std::string city, std::string street, std::string building)
    : city_(city),
      street_(street),
      building_(building)
{
}

std::string Address::getFullAddress() const {
    return city_ + ", " + street_ + ", " + building_;
}

bool Address::isValid() const {
    return !city_.empty() && !street_.empty() && !building_.empty();
}

const std::string& Address::getCity() const {
    return city_;
}

void Address::setCity(const std::string& city) {
    city_ = city;
}

const std::string& Address::getStreet() const {
    return street_;
}

void Address::setStreet(const std::string& street) {
    street_ = street;
}

const std::string& Address::getBuilding() const {
    return building_;
}

void Address::setBuilding(const std::string& building) {
    building_ = building;
}

// Address — почтовый адрес: город, улица и номер дома.
// getFullAddress собирает строку «город, улица, дом»; isValid требует, чтобы все части были заданы.
