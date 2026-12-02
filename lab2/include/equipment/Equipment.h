#pragma once

#include <memory>
#include <string>

class Store;

/**
 * @brief Оборудование магазина (базовый класс).
 */
class Equipment {
public:
    Equipment(std::string name, std::string serialNumber);
    virtual ~Equipment() = default;

    /** @brief Включить оборудование. */
    virtual void turnOn();
    /** @brief Выключить оборудование. */
    void turnOff();

    const std::string& getName() const;
    const std::string& getSerialNumber() const;
    bool isOperational() const;
    std::shared_ptr<Store> getStore() const;
    void setStore(std::shared_ptr<Store> store);

protected:
    bool operational_;

private:
    std::string name_;
    std::string serialNumber_;
    std::shared_ptr<Store> store_;
};
