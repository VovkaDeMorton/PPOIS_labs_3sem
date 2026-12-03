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

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Person | 3 | 2 | Address |
| Employee | 4 | 3 | Person, Store |
| Cashier | 3 | 2 | Employee, CashRegister |
| Manager | 3 | 2 | Employee, Store |
| StoreDirector | 3 | 2 | Manager, Store |
| WarehouseWorker | 3 | 2 | Employee, Warehouse |
| Supplier | 3 | 2 | Address, Product |
| Customer | 3 | 3 | LoyaltyCard, Receipt |
| Store | 4 | 3 | Address, Product, Employee |
| StoreBranch | 3 | 3 | Store, Address |
| Address | 3 | 2 | — |
| Product | 3 | 3 | ProductCategory, Supplier, Price |
| ProductCategory | 3 | 3 | Product |
| Brand | 3 | 2 | Product |
| Barcode | 2 | 2 | Product |
| Price | 3 | 3 | Product, Discount |
| Discount | 3 | 2 | Product, Promotion |
| Promotion | 3 | 2 | PromotionRule, Product |
| PromotionRule | 3 | 2 | Promotion |
| StockItem | 3 | 3 | Product, Warehouse |
| Batch | 3 | 2 | Product, Delivery |
| Warehouse | 3 | 3 | Address, StorageZone |
| StorageZone | 3 | 2 | Warehouse |
| Inventory | 3 | 2 | Warehouse, InventoryRecord |
| InventoryRecord | 3 | 2 | StockItem, Inventory |
| Delivery | 3 | 2 | Supplier, Warehouse, DeliveryItem |
| DeliveryItem | 3 | 2 | Delivery, Product |
| SupplierContract | 3 | 2 | Supplier, Store |
| Receipt | 3 | 3 | Customer, Cashier, Payment |
| ReceiptItem | 3 | 3 | Receipt, Product |
| CashRegister | 3 | 3 | Store, Cashier |
| Payment | 3 | 2 | Receipt, PaymentMethod |
| PaymentMethod | 2 | 2 | — |
| CardPayment | 3 | 2 | Payment, BankCard |
| CashPayment | 3 | 2 | Payment |
| BankCard | 3 | 2 | Customer, CardPayment |
| Transaction | 3 | 2 | Payment, CashRegister |
| Return | 3 | 2 | Receipt, ReceiptItem |
| Basket | 3 | 2 | Customer, ReceiptItem |
| Order | 3 | 3 | Customer, Basket, Delivery |
| OnlineOrder | 3 | 2 | Order, Customer, Address |
| LoyaltyProgram | 3 | 3 | LoyaltyCard, Customer |
| LoyaltyCard | 3 | 3 | Customer, LoyaltyProgram |
| Review | 3 | 2 | Customer, Product |
| Complaint | 3 | 2 | Customer, Store |
| SalesReport | 3 | 3 | Store, Receipt |
| InventoryReport | 3 | 3 | Inventory, Warehouse |
| Analytics | 3 | 3 | SalesReport, InventoryReport |
| Expense | 3 | 2 | Store |
| ExpenseTracker | 2 | 3 | Expense |
| Payroll | 3 | 2 | Employee, Salary |
| Salary | 3 | 2 | Employee, Payroll |
| Shift | 3 | 2 | Employee, WorkSchedule |
| WorkSchedule | 3 | 2 | Employee, Shift |
| Equipment | 3 | 2 | Store |
| Refrigerator | 3 | 2 | Equipment, Product |
| Scales | 2 | 2 | Equipment |
| Scanner | 2 | 2 | Equipment, Barcode |
| Notification | 3 | 2 | Customer, Employee |
| License | 3 | 2 | Store |

## Исключения

Все собственные исключения наследуются от базового класса `MarketException`,
который, в свою очередь, наследуется от `std::runtime_error`.

1. `MarketException` — базовое исключение домена.
2. `ProductNotFoundException` — товар не найден.
3. `OutOfStockException` — товара нет в наличии.
4. `ExpiredProductException` — истёк срок годности.
5. `InvalidPriceException` — некорректная цена.
6. `InvalidDiscountException` — некорректная скидка.
7. `InsufficientPaymentException` — недостаточно средств для оплаты.
8. `InvalidCardException` — некорректная банковская карта.
9. `CustomerNotFoundException` — покупатель не найден.
10. `EmployeeNotFoundException` — сотрудник не найден.
11. `ShiftConflictException` — конфликт смен.
12. `InvalidQuantityException` — некорректное количество.
13. `SupplierContractExpiredException` — истёк договор с поставщиком.
14. `WarehouseCapacityException` — превышена вместимость склада.
15. `InvalidBarcodeException` — некорректный штрихкод.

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
