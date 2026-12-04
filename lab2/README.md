# Лабораторная работа №2: Объектно-ориентированное проектирование (домен «Минимаркет»)

## Описание

Объектная модель предметной области **«Минимаркет»** — небольшого розничного
магазина самообслуживания. Модель описывает людей и их роли, товарный каталог,
склад и запасы, продажи и денежные операции, программу лояльности, финансы,
оборудование и сервисные сущности.

Проект реализует принципы ООП (инкапсуляция, наследование, полиморфизм,
композиция/агрегация), разделяет интерфейс (`.h`) и реализацию (`.cpp`),
содержит собственные классы исключений и покрыт юнит-тестами (GoogleTest).

## Реализованные требования

| Требование | Минимум | Реализовано |
|---|---|---|
| Классы | ≥ 50 | **75** (60 доменных + 15 исключений) |
| Поля (суммарно) | ≥ 150 | **215** |
| Поведения (содержательные методы) | ≥ 100 | **144** |
| Ассоциации | ≥ 30 | **110** |
| Собственные исключения | ≥ 12 | **15** |

## Предметная область

Модель разбита на логические слои:

1. **Люди и роли** (`people`) — сотрудники магазина, поставщики, покупатели.
2. **Товар и каталог** (`catalog`) — товары, категории, бренды, цены, скидки и акции.
3. **Склад и запасы** (`inventory`) — партии товара, склады, зоны хранения, поставки.
4. **Продажи и деньги** (`sales`) — чеки, кассы, платежи, заказы, возвраты.
5. **Лояльность** (`loyalty`) — программа лояльности, отзывы, жалобы.
6. **Финансы** (`finance`) — отчёты, аналитика, расходы, зарплаты, смены.
7. **Оборудование** (`equipment`) — холодильники, весы, сканеры.
8. **Сервис** (`services`) — уведомления и лицензии.

## Структура проекта

- `include/<модуль>/*.h` — заголовочные файлы классов (по одному на класс).
- `src/<модуль>/*.cpp` — реализация классов.
- `src/main.cpp` — консольный интерфейс (CLI).
- `tests/test_*.cpp` — юнит-тесты (GoogleTest), по файлу на модуль.
- `docs/html/index.html` — документация Doxygen.
- `CMakeLists.txt` — сборка проекта и тестов.
- `Doxyfile` — конфигурация Doxygen.

Модули: `people`, `store`, `catalog`, `inventory`, `sales`, `loyalty`,
`finance`, `equipment`, `services`, `exceptions`.

## Объектная модель

### Таблица классов

| Класс | Путь к файлу | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|---|
| Person | `include/people/Person.h` | 3 | 2 | Address |
| Employee | `include/people/Employee.h` | 4 | 3 | Person, Store |
| Cashier | `include/people/Cashier.h` | 3 | 2 | Employee, CashRegister |
| Manager | `include/people/Manager.h` | 3 | 2 | Employee, Store |
| StoreDirector | `include/people/StoreDirector.h` | 3 | 2 | Manager, Store |
| WarehouseWorker | `include/people/WarehouseWorker.h` | 3 | 2 | Employee, Warehouse |
| Supplier | `include/people/Supplier.h` | 3 | 2 | Address, Product |
| Customer | `include/people/Customer.h` | 3 | 3 | LoyaltyCard, Receipt |
| Store | `include/store/Store.h` | 4 | 3 | Address, Product, Employee |
| StoreBranch | `include/store/StoreBranch.h` | 3 | 3 | Store, Address |
| Address | `include/store/Address.h` | 3 | 2 | — |
| Product | `include/catalog/Product.h` | 3 | 3 | ProductCategory, Supplier, Price |
| ProductCategory | `include/catalog/ProductCategory.h` | 3 | 3 | Product |
| Brand | `include/catalog/Brand.h` | 3 | 2 | Product |
| Barcode | `include/catalog/Barcode.h` | 2 | 2 | Product |
| Price | `include/catalog/Price.h` | 3 | 3 | Product, Discount |
| Discount | `include/catalog/Discount.h` | 3 | 2 | Product, Promotion |
| Promotion | `include/catalog/Promotion.h` | 3 | 2 | PromotionRule, Product |
| PromotionRule | `include/catalog/PromotionRule.h` | 3 | 2 | Promotion |
| StockItem | `include/inventory/StockItem.h` | 3 | 3 | Product, Warehouse |
| Batch | `include/inventory/Batch.h` | 3 | 2 | Product, Delivery |
| Warehouse | `include/inventory/Warehouse.h` | 3 | 3 | Address, StorageZone |
| StorageZone | `include/inventory/StorageZone.h` | 3 | 2 | Warehouse |
| Inventory | `include/inventory/Inventory.h` | 3 | 2 | Warehouse, InventoryRecord |
| InventoryRecord | `include/inventory/InventoryRecord.h` | 3 | 2 | StockItem, Inventory |
| Delivery | `include/inventory/Delivery.h` | 3 | 2 | Supplier, Warehouse, DeliveryItem |
| DeliveryItem | `include/inventory/DeliveryItem.h` | 3 | 2 | Delivery, Product |
| SupplierContract | `include/inventory/SupplierContract.h` | 3 | 2 | Supplier, Store |
| Receipt | `include/sales/Receipt.h` | 3 | 3 | Customer, Cashier, Payment |
| ReceiptItem | `include/sales/ReceiptItem.h` | 3 | 3 | Receipt, Product |
| CashRegister | `include/sales/CashRegister.h` | 3 | 3 | Store, Cashier |
| Payment | `include/sales/Payment.h` | 3 | 2 | Receipt, PaymentMethod |
| PaymentMethod | `include/sales/PaymentMethod.h` | 2 | 2 | — |
| CardPayment | `include/sales/CardPayment.h` | 3 | 2 | Payment, BankCard |
| CashPayment | `include/sales/CashPayment.h` | 3 | 2 | Payment |
| BankCard | `include/sales/BankCard.h` | 3 | 2 | Customer, CardPayment |
| Transaction | `include/sales/Transaction.h` | 3 | 2 | Payment, CashRegister |
| Return | `include/sales/Return.h` | 3 | 2 | Receipt, ReceiptItem |
| Basket | `include/sales/Basket.h` | 3 | 2 | Customer, ReceiptItem |
| Order | `include/sales/Order.h` | 3 | 3 | Customer, Basket, Delivery |
| OnlineOrder | `include/sales/OnlineOrder.h` | 3 | 2 | Order, Customer, Address |
| LoyaltyProgram | `include/loyalty/LoyaltyProgram.h` | 3 | 3 | LoyaltyCard, Customer |
| LoyaltyCard | `include/loyalty/LoyaltyCard.h` | 3 | 3 | Customer, LoyaltyProgram |
| Review | `include/loyalty/Review.h` | 3 | 2 | Customer, Product |
| Complaint | `include/loyalty/Complaint.h` | 3 | 2 | Customer, Store |
| SalesReport | `include/finance/SalesReport.h` | 3 | 3 | Store, Receipt |
| InventoryReport | `include/finance/InventoryReport.h` | 3 | 3 | Inventory, Warehouse |
| Analytics | `include/finance/Analytics.h` | 3 | 3 | SalesReport, InventoryReport |
| Expense | `include/finance/Expense.h` | 3 | 2 | Store |
| ExpenseTracker | `include/finance/ExpenseTracker.h` | 2 | 3 | Expense |
| Payroll | `include/finance/Payroll.h` | 3 | 2 | Employee, Salary |
| Salary | `include/finance/Salary.h` | 3 | 2 | Employee, Payroll |
| Shift | `include/finance/Shift.h` | 3 | 2 | Employee, WorkSchedule |
| WorkSchedule | `include/finance/WorkSchedule.h` | 3 | 2 | Employee, Shift |
| Equipment | `include/equipment/Equipment.h` | 3 | 2 | Store |
| Refrigerator | `include/equipment/Refrigerator.h` | 3 | 2 | Equipment, Product |
| Scales | `include/equipment/Scales.h` | 2 | 2 | Equipment |
| Scanner | `include/equipment/Scanner.h` | 2 | 2 | Equipment, Barcode |
| Notification | `include/services/Notification.h` | 3 | 2 | Customer, Employee |
| License | `include/services/License.h` | 3 | 2 | Store |

## Исключения

Все собственные исключения наследуются от базового класса `MarketException`,
который, в свою очередь, наследуется от `std::runtime_error`.

1. `MarketException` (`include/exceptions/MarketException.h`) — базовое исключение домена.
2. `ProductNotFoundException` (`include/exceptions/ProductNotFoundException.h`) — товар не найден.
3. `OutOfStockException` (`include/exceptions/OutOfStockException.h`) — товара нет в наличии.
4. `ExpiredProductException` (`include/exceptions/ExpiredProductException.h`) — истёк срок годности.
5. `InvalidPriceException` (`include/exceptions/InvalidPriceException.h`) — некорректная цена.
6. `InvalidDiscountException` (`include/exceptions/InvalidDiscountException.h`) — некорректная скидка.
7. `InsufficientPaymentException` (`include/exceptions/InsufficientPaymentException.h`) — недостаточно средств для оплаты.
8. `InvalidCardException` (`include/exceptions/InvalidCardException.h`) — некорректная банковская карта.
9. `CustomerNotFoundException` (`include/exceptions/CustomerNotFoundException.h`) — покупатель не найден.
10. `EmployeeNotFoundException` (`include/exceptions/EmployeeNotFoundException.h`) — сотрудник не найден.
11. `ShiftConflictException` (`include/exceptions/ShiftConflictException.h`) — конфликт смен.
12. `InvalidQuantityException` (`include/exceptions/InvalidQuantityException.h`) — некорректное количество.
13. `SupplierContractExpiredException` (`include/exceptions/SupplierContractExpiredException.h`) — истёк договор с поставщиком.
14. `WarehouseCapacityException` (`include/exceptions/WarehouseCapacityException.h`) — превышена вместимость склада.
15. `InvalidBarcodeException` (`include/exceptions/InvalidBarcodeException.h`) — некорректный штрихкод.

## Ассоциации

Ассоциация — это связь между классами: класс считается связанным с другим, если
он содержит объект другого класса в качестве поля или принимает его как параметр
метода. В таблице классов для каждого класса перечислены связанные классы.

Примеры связей:

- `Store` агрегирует `Address`, а также списки `Product`, `Employee`, `CashRegister`.
- `Receipt` ссылается на `Customer`, `Cashier`, `Payment` и содержит `ReceiptItem`.
- `Warehouse` содержит `Address` и список `StorageZone`, хранит `StockItem`.
- `Order` связан с `Customer`, `Basket` и `Delivery`.

## Сборка и запуск

```bash
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
cmake --build .
```

### Запуск приложения:

```bash
./lab2_app.exe
```

### Запуск тестов:

```bash
ctest --output-on-failure
```

### Генерация документации (Doxygen):

```bash
cd ..
doxygen Doxyfile
```

Документация находится в папке `docs/html/index.html`.
