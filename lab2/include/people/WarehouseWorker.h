#pragma once

#include "Employee.h"

#include <memory>
#include <string>

class Delivery;
class Warehouse;

/**
 * @brief Складской работник: приём поставок и размещение товара.
 */
class WarehouseWorker : public Employee {
public:
    WarehouseWorker(std::string firstName, std::string lastName, std::string employeeId);
    ~WarehouseWorker() override = default;

    /** @brief Принять поставку. */
    void receiveDelivery(std::shared_ptr<Delivery> delivery);
    /** @brief Разместить товар на складе. */
    void placeStock(std::shared_ptr<Warehouse> warehouse);

    std::shared_ptr<Warehouse> getWarehouse() const;
    void setWarehouse(std::shared_ptr<Warehouse> warehouse);
    const std::string& getCurrentTask() const;
    void setCurrentTask(const std::string& task);

private:
    std::shared_ptr<Warehouse> warehouse_;
    std::string currentTask_;
    bool shiftActive_;
};
