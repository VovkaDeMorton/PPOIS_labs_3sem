#include "people/WarehouseWorker.h"
#include "inventory/Delivery.h"

WarehouseWorker::WarehouseWorker(std::string firstName, std::string lastName, std::string employeeId)
    : Employee(firstName, lastName, employeeId, "Складской работник"),
      shiftActive_(false)
{
}

void WarehouseWorker::receiveDelivery(std::shared_ptr<Delivery> delivery) {
    if (delivery) {
        delivery->complete();
    }
    currentTask_ = "Приём поставки";
}

void WarehouseWorker::placeStock(std::shared_ptr<Warehouse> warehouse) {
    warehouse_ = warehouse;
    currentTask_ = "Размещение товара";
}

std::shared_ptr<Warehouse> WarehouseWorker::getWarehouse() const {
    return warehouse_;
}

void WarehouseWorker::setWarehouse(std::shared_ptr<Warehouse> warehouse) {
    warehouse_ = warehouse;
}

const std::string& WarehouseWorker::getCurrentTask() const {
    return currentTask_;
}

void WarehouseWorker::setCurrentTask(const std::string& task) {
    currentTask_ = task;
}

// WarehouseWorker : Employee — складской работник: склад и текущая задача.
// receiveDelivery принимает поставку (помечает её завершённой), placeStock закрепляет склад.
