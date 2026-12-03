#include <gtest/gtest.h>

#include <memory>

#include "store/Address.h"
#include "store/Store.h"
#include "store/StoreBranch.h"
#include "catalog/Product.h"
#include "catalog/Barcode.h"
#include "catalog/ProductCategory.h"
#include "people/Employee.h"
#include "sales/CashRegister.h"
#include "inventory/Warehouse.h"

// Address: город, улица, дом, полный адрес и валидность.
TEST(AddressTest, BasicFields) {
    Address address("Москва", "Ленина", "1");
    EXPECT_EQ(address.getCity(), "Москва");
    EXPECT_EQ(address.getStreet(), "Ленина");
    EXPECT_EQ(address.getBuilding(), "1");
    EXPECT_EQ(address.getFullAddress(), "Москва, Ленина, 1");
    EXPECT_TRUE(address.isValid());
}

TEST(AddressTest, Invalid) {
    Address address("", "Ленина", "1");
    EXPECT_FALSE(address.isValid());
    address.setCity("Москва");
    EXPECT_TRUE(address.isValid());
    address.setStreet("");
    EXPECT_FALSE(address.isValid());
    address.setStreet("Тверская");
    address.setBuilding("");
    EXPECT_FALSE(address.isValid());
}

// Store: товары, сотрудники, кассы, поиск по штрихкоду, склад.
TEST(StoreTest, BasicFields) {
    auto address = std::make_shared<Address>("Москва", "Ленина", "1");
    Store store("Минимаркет", address);
    EXPECT_EQ(store.getName(), "Минимаркет");
    EXPECT_EQ(store.getAddress(), address);
    EXPECT_TRUE(store.getProducts().empty());
    EXPECT_TRUE(store.getEmployees().empty());
    EXPECT_TRUE(store.getCashRegisters().empty());
    EXPECT_EQ(store.getWarehouse(), nullptr);
}

TEST(StoreTest, FindProductByBarcode) {
    Store store("Минимаркет", nullptr);
    auto barcode = std::make_shared<Barcode>("4600000000011", "EAN-13");
    auto category = std::make_shared<ProductCategory>("Молочное", "desc");
    auto product = std::make_shared<Product>("Молоко", barcode, category);
    store.addProduct(product);
    EXPECT_EQ(store.getProducts().size(), 1u);
    EXPECT_EQ(store.findProductByBarcode("4600000000011"), product);
    EXPECT_EQ(store.findProductByBarcode("0000000000000"), nullptr);
}

TEST(StoreTest, AddEmployeeAndRegister) {
    Store store("Минимаркет", nullptr);
    auto employee = std::make_shared<Employee>("Анна", "Иванова", "E001", "Кассир");
    store.addEmployee(employee);
    store.addEmployee(nullptr);
    EXPECT_EQ(store.getEmployees().size(), 1u);
    auto cashRegister = std::make_shared<CashRegister>("KASSA-1", nullptr);
    store.addCashRegister(cashRegister);
    EXPECT_EQ(store.getCashRegisters().size(), 1u);
}

TEST(StoreTest, Warehouse) {
    Store store("Минимаркет", nullptr);
    auto address = std::make_shared<Address>("Москва", "Складская", "7");
    auto warehouse = std::make_shared<Warehouse>(address, 100);
    store.setWarehouse(warehouse);
    EXPECT_EQ(store.getWarehouse(), warehouse);
}

// StoreBranch: филиал, открытие/закрытие, полное имя.
TEST(StoreBranchTest, BasicFields) {
    auto address = std::make_shared<Address>("Москва", "Тверская", "5");
    auto store = std::make_shared<Store>("Минимаркет", address);
    StoreBranch branch("Северный", address, store);
    EXPECT_EQ(branch.getBranchName(), "Северный");
    EXPECT_EQ(branch.getParentStore(), store);
    EXPECT_EQ(branch.getAddress(), address);
    EXPECT_NE(branch.getFullName().find("Северный"), std::string::npos);
    EXPECT_NE(branch.getFullName().find("Минимаркет"), std::string::npos);
}

TEST(StoreBranchTest, OpenClose) {
    StoreBranch branch("Северный", nullptr, nullptr);
    EXPECT_FALSE(branch.isOpen());
    branch.open();
    EXPECT_TRUE(branch.isOpen());
    branch.close();
    EXPECT_FALSE(branch.isOpen());
    EXPECT_EQ(branch.getFullName(), "Северный");
}
