#include <gtest/gtest.h>

#include <memory>

#include "inventory/Batch.h"
#include "inventory/Delivery.h"
#include "inventory/DeliveryItem.h"
#include "inventory/Inventory.h"
#include "inventory/InventoryRecord.h"
#include "inventory/StockItem.h"
#include "inventory/StorageZone.h"
#include "inventory/SupplierContract.h"
#include "inventory/Warehouse.h"
#include "catalog/Product.h"
#include "catalog/Barcode.h"
#include "catalog/Price.h"
#include "catalog/ProductCategory.h"
#include "people/Supplier.h"
#include "store/Address.h"
#include "store/Store.h"

// Batch: стоимость партии и опустошение.
TEST(BatchTest, TotalCostAndDepletion) {
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    product->setPrice(std::make_shared<Price>(90.0, "RUB"));
    Batch batch(product, 10, "2026-01-01");
    EXPECT_EQ(batch.getQuantity(), 10);
    EXPECT_DOUBLE_EQ(batch.getTotalCost(), 900.0);
    EXPECT_FALSE(batch.isDepleted());
    batch.setQuantity(0);
    EXPECT_TRUE(batch.isDepleted());
    EXPECT_EQ(batch.getProductionDate(), "2026-01-01");
    EXPECT_EQ(batch.getProduct(), product);
}

TEST(BatchTest, NoProduct) {
    Batch batch(nullptr, 5, "2026-01-01");
    EXPECT_DOUBLE_EQ(batch.getTotalCost(), 0.0);
}

// DeliveryItem: стоимость позиции и имя товара.
TEST(DeliveryItemTest, Cost) {
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    DeliveryItem item(product, 4, 50.0);
    EXPECT_EQ(item.getQuantity(), 4);
    EXPECT_DOUBLE_EQ(item.getUnitCost(), 50.0);
    EXPECT_DOUBLE_EQ(item.getTotalCost(), 200.0);
    EXPECT_EQ(item.getProductName(), "Молоко");
    item.setQuantity(2);
    item.setUnitCost(10.0);
    EXPECT_DOUBLE_EQ(item.getTotalCost(), 20.0);
}

TEST(DeliveryItemTest, NoProduct) {
    DeliveryItem item(nullptr, 1, 10.0);
    EXPECT_TRUE(item.getProductName().empty());
}

// Delivery: позиции и завершение.
TEST(DeliveryTest, ItemsAndCompletion) {
    Delivery delivery(nullptr, nullptr, "2026-01-01");
    EXPECT_FALSE(delivery.isCompleted());
    EXPECT_EQ(delivery.getDeliveryDate(), "2026-01-01");
    delivery.addItem(std::make_shared<DeliveryItem>(nullptr, 1, 10.0));
    delivery.addItem(nullptr);
    EXPECT_EQ(delivery.getItems().size(), 1u);
    delivery.complete();
    EXPECT_TRUE(delivery.isCompleted());
}

// StockItem: количество, срок годности.
TEST(StockItemTest, Quantity) {
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    StockItem item(product, 10, "2999-01-01");
    EXPECT_EQ(item.getQuantity(), 10);
    item.increase(5);
    EXPECT_EQ(item.getQuantity(), 15);
    item.increase(-3);
    EXPECT_EQ(item.getQuantity(), 15);
    item.decrease(5);
    EXPECT_EQ(item.getQuantity(), 10);
    item.decrease(-1);
    EXPECT_EQ(item.getQuantity(), 10);
    EXPECT_EQ(item.getProduct(), product);
}

TEST(StockItemTest, Expiry) {
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    StockItem expired(product, 1, "2000-01-01");
    EXPECT_TRUE(expired.isExpired());
    StockItem fresh(product, 1, "2999-01-01");
    EXPECT_FALSE(fresh.isExpired());
    StockItem noDate(product, 1, "");
    EXPECT_FALSE(noDate.isExpired());
    expired.setExpiryDate("2999-01-01");
    EXPECT_FALSE(expired.isExpired());
}

// StorageZone: вместимость и добавление позиций.
TEST(StorageZoneTest, Capacity) {
    StorageZone zone("Сухой склад", 2);
    EXPECT_EQ(zone.getName(), "Сухой склад");
    EXPECT_EQ(zone.getCapacity(), 2);
    EXPECT_TRUE(zone.hasFreeSpace());
    EXPECT_FALSE(zone.addItem(nullptr));
    EXPECT_TRUE(zone.addItem(std::make_shared<StockItem>(nullptr, 1, "")));
    EXPECT_TRUE(zone.addItem(std::make_shared<StockItem>(nullptr, 1, "")));
    EXPECT_FALSE(zone.hasFreeSpace());
    EXPECT_FALSE(zone.addItem(std::make_shared<StockItem>(nullptr, 1, "")));
    EXPECT_EQ(zone.getUsedSpace(), 2);
}

// Warehouse: зоны, размещение, резервирование, остаток.
TEST(WarehouseTest, AddStockAndCapacity) {
    auto address = std::make_shared<Address>("Москва", "Складская", "7");
    Warehouse warehouse(address, 2);
    EXPECT_EQ(warehouse.getCapacity(), 2);
    EXPECT_EQ(warehouse.getAddress(), address);
    EXPECT_FALSE(warehouse.addStock(nullptr));
    EXPECT_TRUE(warehouse.addStock(std::make_shared<StockItem>(nullptr, 10, "")));
    EXPECT_TRUE(warehouse.addStock(std::make_shared<StockItem>(nullptr, 5, "")));
    EXPECT_FALSE(warehouse.addStock(std::make_shared<StockItem>(nullptr, 1, "")));
    EXPECT_EQ(warehouse.getStock().size(), 2u);
    EXPECT_EQ(warehouse.getTotalQuantity(), 15);
}

TEST(WarehouseTest, ReserveStock) {
    auto address = std::make_shared<Address>("Москва", "Складская", "7");
    Warehouse warehouse(address, 10);
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    warehouse.addStock(std::make_shared<StockItem>(product, 20, ""));
    EXPECT_TRUE(warehouse.reserveStock(product, 5));
    EXPECT_EQ(warehouse.getTotalQuantity(), 15);
    EXPECT_FALSE(warehouse.reserveStock(product, 100));
    EXPECT_FALSE(warehouse.reserveStock(nullptr, 1));
    EXPECT_FALSE(warehouse.reserveStock(product, 0));
    auto unknown = std::make_shared<Product>("Хлеб", nullptr, nullptr);
    EXPECT_FALSE(warehouse.reserveStock(unknown, 1));
}

TEST(WarehouseTest, Zones) {
    Warehouse warehouse(nullptr, 10);
    auto zone = std::make_shared<StorageZone>("Холодильный", 5);
    warehouse.addZone(zone);
    warehouse.addZone(nullptr);
    EXPECT_EQ(warehouse.getZones().size(), 1u);
    EXPECT_EQ(warehouse.getZones().front(), zone);
}

// InventoryRecord: расхождение и согласованность.
TEST(InventoryRecordTest, Discrepancy) {
    auto stockItem = std::make_shared<StockItem>(nullptr, 10, "");
    InventoryRecord record(stockItem, 10, 8);
    EXPECT_EQ(record.getExpectedQuantity(), 10);
    EXPECT_EQ(record.getActualQuantity(), 8);
    EXPECT_EQ(record.getDiscrepancy(), -2);
    EXPECT_FALSE(record.isConsistent());
    record.setActualQuantity(10);
    EXPECT_TRUE(record.isConsistent());
    EXPECT_EQ(record.getStockItem(), stockItem);
}

// Inventory: проверка, записи, расхождения.
TEST(InventoryTest, PerformCheckAndDiscrepancies) {
    auto inventory = std::make_shared<Inventory>(nullptr, "");
    EXPECT_TRUE(inventory->getLastCheckDate().empty());
    inventory->performCheck();
    EXPECT_FALSE(inventory->getLastCheckDate().empty());
    inventory->addRecord(std::make_shared<InventoryRecord>(nullptr, 5, 5));
    inventory->addRecord(std::make_shared<InventoryRecord>(nullptr, 5, 3));
    inventory->addRecord(nullptr);
    EXPECT_EQ(inventory->getRecords().size(), 2u);
    EXPECT_EQ(inventory->findDiscrepancies().size(), 1u);
}

// SupplierContract: срок действия и продление.
TEST(SupplierContractTest, Expiry) {
    auto supplier = std::make_shared<Supplier>("ПоставщикПлюс", nullptr);
    SupplierContract contract(supplier, nullptr, "2000-01-01");
    EXPECT_TRUE(contract.isExpired());
    EXPECT_EQ(contract.getSupplier(), supplier);
    contract.renew("2999-01-01");
    EXPECT_FALSE(contract.isExpired());
    EXPECT_EQ(contract.getExpiryDate(), "2999-01-01");
    SupplierContract empty(supplier, nullptr, "");
    EXPECT_FALSE(empty.isExpired());
}
