#include <gtest/gtest.h>

#include <memory>

#include "people/Person.h"
#include "people/Employee.h"
#include "people/Customer.h"
#include "people/Cashier.h"
#include "people/Manager.h"
#include "people/StoreDirector.h"
#include "people/WarehouseWorker.h"
#include "people/Supplier.h"
#include "store/Address.h"
#include "store/Store.h"
#include "catalog/Product.h"
#include "catalog/Barcode.h"
#include "catalog/ProductCategory.h"
#include "sales/Receipt.h"
#include "sales/ReceiptItem.h"
#include "sales/CashPayment.h"

// Person: имя, фамилия, полное имя, описание, адрес.
TEST(PersonTest, BasicFields) {
    Person person("Иван", "Петров");
    EXPECT_EQ(person.getFirstName(), "Иван");
    EXPECT_EQ(person.getLastName(), "Петров");
    EXPECT_EQ(person.getFullName(), "Иван Петров");
    EXPECT_NE(person.describe().find("Иван Петров"), std::string::npos);
    EXPECT_EQ(person.getAddress(), nullptr);
}

TEST(PersonTest, Setters) {
    Person person("Иван", "Петров");
    person.setFirstName("Пётр");
    person.setLastName("Сидоров");
    auto address = std::make_shared<Address>("Москва", "Ленина", "1");
    person.setAddress(address);
    EXPECT_EQ(person.getFullName(), "Пётр Сидоров");
    EXPECT_EQ(person.getAddress(), address);
}

// Employee: должность, табельный номер, повышение, описание.
TEST(EmployeeTest, BasicFields) {
    Employee employee("Анна", "Иванова", "E001", "Продавец");
    EXPECT_EQ(employee.getEmployeeId(), "E001");
    EXPECT_EQ(employee.getPosition(), "Продавец");
    EXPECT_NE(employee.describe().find("Анна Иванова"), std::string::npos);
    EXPECT_NE(employee.describe().find("Продавец"), std::string::npos);
}

TEST(EmployeeTest, PromoteAndStore) {
    Employee employee("Анна", "Иванова", "E001", "Продавец");
    employee.promote("Старший продавец");
    EXPECT_EQ(employee.getPosition(), "Старший продавец");
    employee.setHireDate("2026-01-10");
    EXPECT_EQ(employee.getHireDate(), "2026-01-10");
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    employee.setStore(store);
    EXPECT_EQ(employee.getStore(), store);
}

// Customer: телефон, покупки, сумма трат, карта лояльности.
TEST(CustomerTest, BasicFields) {
    Customer customer("Сергей", "Соколов", "+79001112233");
    EXPECT_EQ(customer.getPhone(), "+79001112233");
    EXPECT_FALSE(customer.hasLoyaltyCard());
    EXPECT_EQ(customer.getLoyaltyCard(), nullptr);
    EXPECT_DOUBLE_EQ(customer.getTotalSpent(), 0.0);
}

TEST(CustomerTest, Purchases) {
    Customer customer("Сергей", "Соколов", "+79001112233");
    auto barcode = std::make_shared<Barcode>("4600000000011", "EAN-13");
    auto category = std::make_shared<ProductCategory>("Молочное", "desc");
    auto product = std::make_shared<Product>("Молоко", barcode, category);
    auto receipt = std::make_shared<Receipt>(std::make_shared<Customer>(customer), nullptr);
    receipt->addItem(std::make_shared<ReceiptItem>(product, 2, 50.0));
    customer.addPurchase(receipt);
    EXPECT_EQ(customer.getPurchaseHistory().size(), 1u);
    EXPECT_DOUBLE_EQ(customer.getTotalSpent(), 100.0);
}

// Cashier: смена, обработка оплаты, касса.
TEST(CashierTest, Shift) {
    Cashier cashier("Анна", "Иванова", "E001");
    EXPECT_FALSE(cashier.isShiftActive());
    cashier.openShift();
    EXPECT_TRUE(cashier.isShiftActive());
    cashier.closeShift();
    EXPECT_FALSE(cashier.isShiftActive());
}

TEST(CashierTest, ProcessPayment) {
    Cashier cashier("Анна", "Иванова", "E001");
    auto payment = std::make_shared<CashPayment>(100.0, nullptr, 150.0);
    EXPECT_TRUE(cashier.processPayment(payment));
    EXPECT_DOUBLE_EQ(cashier.getTotalProcessed(), 100.0);
    EXPECT_FALSE(cashier.processPayment(nullptr));
}

// Manager: отдел, подчинённые, согласование скидки.
TEST(ManagerTest, SubordinatesAndDiscount) {
    Manager manager("Пётр", "Смирнов", "E002", "Торговый зал");
    EXPECT_EQ(manager.getDepartment(), "Торговый зал");
    auto employee = std::make_shared<Employee>("Иван", "Петров", "E004", "Грузчик");
    manager.addSubordinate(employee);
    EXPECT_EQ(manager.getSubordinates().size(), 1u);
    EXPECT_TRUE(manager.approveDiscount(10.0));
    EXPECT_TRUE(manager.approveDiscount(20.0));
    EXPECT_FALSE(manager.approveDiscount(21.0));
    EXPECT_FALSE(manager.approveDiscount(-1.0));
}

// StoreDirector: бюджет, просмотр отчётов.
TEST(StoreDirectorTest, Budget) {
    StoreDirector director("Ольга", "Кузнецова", "E003");
    EXPECT_DOUBLE_EQ(director.getBudget(), 0.0);
    director.setBudget(500000.0);
    EXPECT_DOUBLE_EQ(director.getBudget(), 500000.0);
}

// WarehouseWorker: приём поставки, размещение.
TEST(WarehouseWorkerTest, Tasks) {
    WarehouseWorker worker("Иван", "Петров", "E004");
    EXPECT_TRUE(worker.getCurrentTask().empty());
    worker.placeStock(nullptr);
    EXPECT_FALSE(worker.getCurrentTask().empty());
    EXPECT_EQ(worker.getWarehouse(), nullptr);
}

// Supplier: товары и поставка.
TEST(SupplierTest, Products) {
    auto address = std::make_shared<Address>("Санкт-Петербург", "Невский", "10");
    Supplier supplier("ПоставщикПлюс", address);
    EXPECT_EQ(supplier.getCompanyName(), "ПоставщикПлюс");
    EXPECT_EQ(supplier.getAddress(), address);
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    supplier.deliver(product, 10);
    EXPECT_EQ(supplier.getSuppliedProducts().size(), 1u);
    supplier.deliver(product, 0);
    EXPECT_EQ(supplier.getSuppliedProducts().size(), 1u);
}
