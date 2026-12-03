#include <gtest/gtest.h>

#include <memory>

#include "equipment/Equipment.h"
#include "equipment/Refrigerator.h"
#include "equipment/Scales.h"
#include "equipment/Scanner.h"
#include "catalog/Barcode.h"
#include "catalog/Product.h"
#include "store/Store.h"

// Equipment: базовое оборудование.
TEST(EquipmentTest, BasicFields) {
    Equipment equipment("Касса", "EQ-0001");
    EXPECT_EQ(equipment.getName(), "Касса");
    EXPECT_EQ(equipment.getSerialNumber(), "EQ-0001");
    EXPECT_FALSE(equipment.isOperational());
    equipment.turnOn();
    EXPECT_TRUE(equipment.isOperational());
    equipment.turnOff();
    EXPECT_FALSE(equipment.isOperational());
    EXPECT_EQ(equipment.getStore(), nullptr);
}

TEST(EquipmentTest, Store) {
    Equipment equipment("Касса", "EQ-0001");
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    equipment.setStore(store);
    EXPECT_EQ(equipment.getStore(), store);
}

// Refrigerator: температурный режим и товары.
TEST(RefrigeratorTest, TemperatureRange) {
    Refrigerator fridge("Холодильник", "FR-0001", 4.0);
    EXPECT_DOUBLE_EQ(fridge.getTemperature(), 4.0);
    EXPECT_TRUE(fridge.isTemperatureSafe());
    EXPECT_TRUE(fridge.setTemperature(8.0));
    EXPECT_DOUBLE_EQ(fridge.getTemperature(), 8.0);
    EXPECT_TRUE(fridge.setTemperature(-25.0));
    EXPECT_TRUE(fridge.isTemperatureSafe());
    EXPECT_FALSE(fridge.setTemperature(-30.0));
    EXPECT_DOUBLE_EQ(fridge.getTemperature(), -25.0);
    EXPECT_FALSE(fridge.setTemperature(20.0));
}

TEST(RefrigeratorTest, CapacityAndProducts) {
    Refrigerator fridge("Холодильник", "FR-0001", 2.0);
    EXPECT_EQ(fridge.getCapacity(), 0);
    fridge.setCapacity(50);
    EXPECT_EQ(fridge.getCapacity(), 50);
    fridge.addProduct(std::make_shared<Product>("Молоко", nullptr, nullptr));
    fridge.addProduct(nullptr);
    EXPECT_EQ(fridge.getProducts().size(), 1u);
    fridge.turnOn();
    EXPECT_TRUE(fridge.isOperational());
}

// Scales: округление и перегруз.
TEST(ScalesTest, WeighAndOverload) {
    Scales scales("Весы", "SC-0001", 15.0);
    EXPECT_DOUBLE_EQ(scales.getMaxWeight(), 15.0);
    EXPECT_DOUBLE_EQ(scales.getPrecision(), 0.01);
    EXPECT_DOUBLE_EQ(scales.weigh(1.234), 1.23);
    EXPECT_DOUBLE_EQ(scales.weigh(1.236), 1.24);
    EXPECT_FALSE(scales.isOverloaded(10.0));
    EXPECT_TRUE(scales.isOverloaded(16.0));
    scales.setMaxWeight(20.0);
    EXPECT_FALSE(scales.isOverloaded(16.0));
}

// Scanner: сканирование штрихкодов.
TEST(ScannerTest, Scan) {
    Scanner scanner("Сканер", "SC-0002");
    Barcode barcode("4600000000011", "EAN-13");
    EXPECT_FALSE(scanner.isConnected());
    EXPECT_TRUE(scanner.scan(barcode).empty());
    EXPECT_EQ(scanner.getScanCount(), 0);
    scanner.setConnected(true);
    EXPECT_TRUE(scanner.isConnected());
    EXPECT_EQ(scanner.scan(barcode), "4600000000011");
    EXPECT_EQ(scanner.getScanCount(), 1);
    scanner.scan(barcode);
    EXPECT_EQ(scanner.getScanCount(), 2);
    scanner.reset();
    EXPECT_EQ(scanner.getScanCount(), 0);
}
