#include "equipment/Equipment.h"

Equipment::Equipment(std::string name, std::string serialNumber)
    : operational_(false),
      name_(name),
      serialNumber_(serialNumber)
{
}

void Equipment::turnOn() {
    operational_ = true;
}

void Equipment::turnOff() {
    operational_ = false;
}

const std::string& Equipment::getName() const {
    return name_;
}

const std::string& Equipment::getSerialNumber() const {
    return serialNumber_;
}

bool Equipment::isOperational() const {
    return operational_;
}

std::shared_ptr<Store> Equipment::getStore() const {
    return store_;
}

void Equipment::setStore(std::shared_ptr<Store> store) {
    store_ = store;
}

// Equipment — базовый класс оборудования: имя, серийный номер и вкл/выкл.
// operational_ (protected) меняют turnOn/turnOff; есть ссылка на магазин.
