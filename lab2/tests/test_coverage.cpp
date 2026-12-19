#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "catalog/Discount.h"
#include "catalog/Price.h"
#include "catalog/Product.h"
#include "catalog/ProductCategory.h"
#include "catalog/Promotion.h"
#include "catalog/PromotionRule.h"
#include "equipment/Scales.h"
#include "finance/Analytics.h"
#include "finance/Expense.h"
#include "finance/InventoryReport.h"
#include "finance/Payroll.h"
#include "finance/Salary.h"
#include "finance/SalesReport.h"
#include "finance/Shift.h"
#include "finance/WorkSchedule.h"
#include "inventory/Batch.h"
#include "inventory/Delivery.h"
#include "inventory/DeliveryItem.h"
#include "inventory/Inventory.h"
#include "inventory/InventoryRecord.h"
#include "inventory/StockItem.h"
#include "inventory/StorageZone.h"
#include "inventory/SupplierContract.h"
#include "inventory/Warehouse.h"
#include "loyalty/LoyaltyCard.h"
#include "loyalty/LoyaltyProgram.h"
#include "loyalty/Review.h"
#include "people/Cashier.h"
#include "people/Customer.h"
#include "people/Employee.h"
#include "people/Manager.h"
#include "people/StoreDirector.h"
#include "people/Supplier.h"
#include "people/WarehouseWorker.h"
#include "sales/BankCard.h"
#include "sales/Basket.h"
#include "sales/CashPayment.h"
#include "sales/CashRegister.h"
#include "sales/Order.h"
#include "sales/Payment.h"
#include "sales/PaymentMethod.h"
#include "sales/Receipt.h"
#include "sales/ReceiptItem.h"
#include "sales/Return.h"
#include "sales/Transaction.h"
#include "store/Address.h"
#include "store/Store.h"
#include "store/StoreBranch.h"

// Дополнительные тесты для «остаточных» связей: закрывают геттеры/сеттеры
// ассоциаций и ветки, не тронутые тематическими наборами тестов.

// Catalog: скидка-акция, формат цены, поставщик товара, набор товаров акции.
TEST(CoverageCatalog, LinksAndFormat) {
    Discount discount(10.0, "2026-01-01", "2026-12-31");
    discount.setPercent(15.0);
    EXPECT_DOUBLE_EQ(discount.getPercent(), 15.0);
    auto promotion = std::make_shared<Promotion>("Осенняя распродажа");
    discount.setPromotion(promotion);
    EXPECT_EQ(discount.getPromotion(), promotion);

    Price price(100.0, "RUB");
    price.setAmount(50.0);
    EXPECT_DOUBLE_EQ(price.getAmount(), 50.0);
    EXPECT_NE(price.format().find("50"), std::string::npos);
    EXPECT_NE(price.format().find("RUB"), std::string::npos);

    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    auto supplier = std::make_shared<Supplier>("ПоставщикПлюс", nullptr);
    product->setSupplier(supplier);
    EXPECT_EQ(product->getSupplier(), supplier);

    ProductCategory category("Бакалея", "Сыпучие продукты");
    category.addProduct(product);
    EXPECT_EQ(category.getProducts().size(), 1u);

    promotion->addProduct(product);
    EXPECT_EQ(promotion->getProducts().size(), 1u);

    PromotionRule rule(">=", 100.0);
    rule.setPromotion(promotion);
    EXPECT_EQ(rule.getPromotion(), promotion);
}

// Equipment: нулевая точность весов возвращает «сырое» значение.
TEST(CoverageEquipment, ScalesPrecision) {
    Scales scales("Весы", "SN-001", 10.0);
    scales.setPrecision(0.0);
    EXPECT_DOUBLE_EQ(scales.weigh(1.234), 1.234);
    scales.setPrecision(0.5);
    EXPECT_DOUBLE_EQ(scales.weigh(1.2), 1.0);
    EXPECT_DOUBLE_EQ(scales.getPrecision(), 0.5);
}

// Finance: магазин расхода, пустой отчёт, надбавка и ведомость оклада.
TEST(CoverageFinance, Links) {
    Expense expense("Аренда", 100.0, "Аренда");
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    expense.setStore(store);
    EXPECT_EQ(expense.getStore(), store);

    InventoryReport report(nullptr, "2026-11");
    report.generate(nullptr);
    EXPECT_TRUE(report.getItems().empty());

    Salary salary(nullptr, 1000.0);
    salary.applyBonus(10.0);
    EXPECT_DOUBLE_EQ(salary.getBonus(), 10.0);
    auto payroll = std::make_shared<Payroll>("2026-11");
    salary.setPayroll(payroll);
    EXPECT_EQ(salary.getPayroll(), payroll);

    Shift shift(nullptr, "9", "17");
    EXPECT_DOUBLE_EQ(shift.duration(), 0.0);
    auto schedule = std::make_shared<WorkSchedule>("2026-11-16");
    shift.setSchedule(schedule);
    EXPECT_EQ(shift.getSchedule(), schedule);

    Analytics analytics(nullptr, std::make_shared<InventoryReport>(nullptr, "2026-11"));
    EXPECT_DOUBLE_EQ(analytics.turnover(), 0.0);
}

// Finance: директор принимает отчёты о продажах и привязан к магазину.
TEST(CoveragePeople, StoreDirectorReports) {
    StoreDirector director("Ольга", "Кузнецова", "E003");
    auto salesReport = std::make_shared<SalesReport>(nullptr, "2026-11");
    director.reviewSalesReport(salesReport);
    director.reviewSalesReport(nullptr);
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    director.setStore(store);
    EXPECT_EQ(director.getStore(), store);
}

// Inventory: связи партии, поставки, позиции, записи и зоны хранения.
TEST(CoverageInventory, Links) {
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    auto delivery = std::make_shared<Delivery>(nullptr, nullptr, "2026-01-01");

    Batch batch(product, 5, "2026-01-01");
    batch.setDelivery(delivery);
    EXPECT_EQ(batch.getDelivery(), delivery);
    EXPECT_EQ(delivery->getSupplier(), nullptr);
    EXPECT_EQ(delivery->getWarehouse(), nullptr);

    DeliveryItem item(product, 2, 10.0);
    EXPECT_EQ(item.getProduct(), product);
    item.setDelivery(delivery);
    EXPECT_EQ(item.getDelivery(), delivery);

    auto warehouse = std::make_shared<Warehouse>(nullptr, 10);
    auto inventory = std::make_shared<Inventory>(warehouse, "2026-11-20");
    EXPECT_EQ(inventory->getWarehouse(), warehouse);
    inventory->setLastCheckDate("2026-11-21");
    EXPECT_EQ(inventory->getLastCheckDate(), "2026-11-21");

    auto stockItem = std::make_shared<StockItem>(product, 10, "2026-06-01");
    auto record = std::make_shared<InventoryRecord>(stockItem, 10, 10);
    record->setInventory(inventory);
    EXPECT_EQ(record->getInventory(), inventory);

    stockItem->setQuantity(7);
    EXPECT_EQ(stockItem->getQuantity(), 7);
    EXPECT_EQ(stockItem->getExpiryDate(), "2026-06-01");
    stockItem->setWarehouse(warehouse);
    EXPECT_EQ(stockItem->getWarehouse(), warehouse);

    auto zone = std::make_shared<StorageZone>("Сухой склад", 5);
    zone->setWarehouse(warehouse);
    EXPECT_EQ(zone->getWarehouse(), warehouse);
    EXPECT_TRUE(zone->getItems().empty());

    auto contract = std::make_shared<SupplierContract>(nullptr, nullptr, "2026-12-31");
    EXPECT_EQ(contract->getStore(), nullptr);

    auto address = std::make_shared<Address>("Москва", "Складская", "7");
    warehouse->setAddress(address);
    EXPECT_EQ(warehouse->getAddress(), address);
}

// Loyalty: владелец и программа карты, текст отзыва.
TEST(CoverageLoyalty, Links) {
    auto customer = std::make_shared<Customer>("Сергей", "Соколов", "+79001112233");
    auto program = std::make_shared<LoyaltyProgram>("Клуб Минимаркет", 1.0);
    auto card = std::make_shared<LoyaltyCard>("LC-0001", customer);
    card->setProgram(program);
    EXPECT_EQ(card->getOwner(), customer);
    EXPECT_EQ(card->getProgram(), program);

    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    Review review(customer, product, 5);
    review.setText("Отличный товар");
    EXPECT_EQ(review.getText(), "Отличный товар");
}

// People: касса кассира, телефон и карта покупателя, магазин менеджера,
// адрес поставщика, приём поставки кладовщиком.
TEST(CoveragePeople, Links) {
    Cashier cashier("Анна", "Иванова", "E001");
    auto cashRegister = std::make_shared<CashRegister>("KASSA-1", nullptr);
    cashier.setCashRegister(cashRegister);
    EXPECT_EQ(cashier.getCashRegister(), cashRegister);

    Customer customer("Сергей", "Соколов", "+79001112233");
    customer.setPhone("+79990000000");
    EXPECT_EQ(customer.getPhone(), "+79990000000");
    auto card = std::make_shared<LoyaltyCard>("LC-0001", nullptr);
    customer.setLoyaltyCard(card);
    EXPECT_TRUE(customer.hasLoyaltyCard());

    Manager manager("Пётр", "Смирнов", "E002", "Торговый зал");
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    manager.setStore(store);
    EXPECT_EQ(manager.getStore(), store);

    Supplier supplier("ПоставщикПлюс", nullptr);
    auto address = std::make_shared<Address>("Москва", "Ленина", "1");
    supplier.setAddress(address);
    EXPECT_EQ(supplier.getAddress(), address);

    WarehouseWorker worker("Иван", "Петров", "E004");
    auto delivery = std::make_shared<Delivery>(nullptr, nullptr, "2026-01-01");
    worker.receiveDelivery(delivery);
    EXPECT_TRUE(delivery->isCompleted());
    worker.receiveDelivery(nullptr);
    auto warehouse = std::make_shared<Warehouse>(nullptr, 10);
    worker.setWarehouse(warehouse);
    EXPECT_EQ(worker.getWarehouse(), warehouse);
    worker.setCurrentTask("Инвентаризация");
    EXPECT_EQ(worker.getCurrentTask(), "Инвентаризация");
}

// Sales: срок карты, заказ, оплата, чек, позиция, возврат, транзакция.
TEST(CoverageSales, Links) {
    auto card = std::make_shared<BankCard>("4111111111111111", nullptr, "12/29");
    card->setExpiryDate("01/30");
    EXPECT_EQ(card->getExpiryDate(), "01/30");

    auto customer = std::make_shared<Customer>("Сергей", "Соколов", "+79001112233");
    auto basket = std::make_shared<Basket>(customer);
    Order order(customer, basket);
    EXPECT_EQ(order.getCustomer(), customer);
    EXPECT_EQ(order.getBasket(), basket);
    auto delivery = std::make_shared<Delivery>(nullptr, nullptr, "2026-01-01");
    order.setDelivery(delivery);
    EXPECT_EQ(order.getDelivery(), delivery);

    Payment payment(100.0, nullptr, nullptr);
    EXPECT_EQ(payment.getReceipt(), nullptr);
    auto method = std::make_shared<PaymentMethod>("Банковская карта", true);
    payment.setMethod(method);
    EXPECT_EQ(payment.getMethod(), method);

    auto cashier = std::make_shared<Cashier>("Анна", "Иванова", "E001");
    auto receipt = std::make_shared<Receipt>(customer, cashier);
    EXPECT_EQ(receipt->getCustomer(), customer);
    EXPECT_EQ(receipt->getCashier(), cashier);
    receipt->setPayment(std::make_shared<CashPayment>(100.0, nullptr, 150.0));
    EXPECT_NE(receipt->getPayment(), nullptr);

    ReceiptItem item(nullptr, 1, 100.0);
    item.setReceipt(receipt);
    EXPECT_EQ(item.getReceipt(), receipt);

    Return refund(receipt, "Брак");
    EXPECT_TRUE(refund.getItems().empty());

    auto cashRegister = std::make_shared<CashRegister>("KASSA-1", nullptr);
    Transaction transaction(nullptr, cashRegister, "2026-11-20");
    EXPECT_EQ(transaction.getPayment(), nullptr);
}

// Store: адрес магазина и адрес филиала.
TEST(CoverageStore, Links) {
    auto address = std::make_shared<Address>("Москва", "Ленина", "1");
    Store store("Минимаркет", nullptr);
    store.setAddress(address);
    EXPECT_EQ(store.getAddress(), address);

    StoreBranch branch("Северный", nullptr, nullptr);
    branch.setAddress(address);
    EXPECT_EQ(branch.getAddress(), address);
}
