#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <cctype>
#include <ctime>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include "store/Address.h"
#include "store/Store.h"
#include "store/StoreBranch.h"

#include "catalog/Barcode.h"
#include "catalog/Brand.h"
#include "catalog/Discount.h"
#include "catalog/Price.h"
#include "catalog/Product.h"
#include "catalog/ProductCategory.h"
#include "catalog/Promotion.h"
#include "catalog/PromotionRule.h"

#include "people/Person.h"
#include "people/Employee.h"
#include "people/Cashier.h"
#include "people/Manager.h"
#include "people/StoreDirector.h"
#include "people/WarehouseWorker.h"
#include "people/Supplier.h"
#include "people/Customer.h"

#include "inventory/Warehouse.h"
#include "inventory/StorageZone.h"
#include "inventory/StockItem.h"
#include "inventory/Inventory.h"
#include "inventory/InventoryRecord.h"
#include "inventory/Batch.h"
#include "inventory/Delivery.h"
#include "inventory/DeliveryItem.h"
#include "inventory/SupplierContract.h"

#include "sales/Basket.h"
#include "sales/Receipt.h"
#include "sales/ReceiptItem.h"
#include "sales/Payment.h"
#include "sales/PaymentMethod.h"
#include "sales/CashPayment.h"
#include "sales/CardPayment.h"
#include "sales/BankCard.h"
#include "sales/Transaction.h"
#include "sales/Return.h"
#include "sales/Order.h"
#include "sales/OnlineOrder.h"
#include "sales/CashRegister.h"

#include "loyalty/LoyaltyProgram.h"
#include "loyalty/LoyaltyCard.h"
#include "loyalty/Review.h"
#include "loyalty/Complaint.h"

#include "finance/SalesReport.h"
#include "finance/InventoryReport.h"
#include "finance/Analytics.h"
#include "finance/Expense.h"
#include "finance/ExpenseTracker.h"
#include "finance/Salary.h"
#include "finance/Payroll.h"
#include "finance/Shift.h"
#include "finance/WorkSchedule.h"

#include "equipment/Equipment.h"
#include "equipment/Refrigerator.h"
#include "equipment/Scales.h"
#include "equipment/Scanner.h"

#include "services/Notification.h"
#include "services/License.h"

#include "exceptions/MarketException.h"
#include "exceptions/CustomerNotFoundException.h"
#include "exceptions/EmployeeNotFoundException.h"
#include "exceptions/ExpiredProductException.h"
#include "exceptions/InsufficientPaymentException.h"
#include "exceptions/InvalidBarcodeException.h"
#include "exceptions/InvalidCardException.h"
#include "exceptions/InvalidDiscountException.h"
#include "exceptions/InvalidPriceException.h"
#include "exceptions/InvalidQuantityException.h"
#include "exceptions/OutOfStockException.h"
#include "exceptions/ProductNotFoundException.h"
#include "exceptions/ShiftConflictException.h"
#include "exceptions/SupplierContractExpiredException.h"
#include "exceptions/WarehouseCapacityException.h"

struct AppState {
    std::shared_ptr<Address> storeAddress;
    std::shared_ptr<Address> supplierAddress;
    std::shared_ptr<Address> deliveryAddress;

    std::shared_ptr<Store> store;
    std::shared_ptr<Warehouse> warehouse;
    std::vector<std::shared_ptr<StorageZone>> zones;
    std::vector<std::shared_ptr<StoreBranch>> branches;

    std::vector<std::shared_ptr<Product>> products;
    std::vector<std::shared_ptr<ProductCategory>> categories;
    std::vector<std::shared_ptr<Brand>> brands;
    std::vector<std::shared_ptr<Promotion>> promotions;
    std::vector<std::shared_ptr<Discount>> discounts;

    std::shared_ptr<Cashier> cashier;
    std::shared_ptr<Manager> manager;
    std::shared_ptr<StoreDirector> director;
    std::shared_ptr<WarehouseWorker> worker;
    std::shared_ptr<Supplier> supplier;
    std::vector<std::shared_ptr<Employee>> employees;
    std::vector<std::shared_ptr<Customer>> customers;

    std::shared_ptr<CashRegister> cashRegister;
    std::shared_ptr<Basket> currentBasket;
    std::shared_ptr<Receipt> currentReceipt;
    std::shared_ptr<Payment> currentPayment;
    std::vector<std::shared_ptr<Receipt>> receipts;
    std::vector<std::shared_ptr<Transaction>> transactions;
    std::shared_ptr<BankCard> card;

    std::shared_ptr<LoyaltyProgram> loyaltyProgram;
    std::vector<std::shared_ptr<LoyaltyCard>> loyaltyCards;
    std::vector<std::shared_ptr<Review>> reviews;
    std::vector<std::shared_ptr<Complaint>> complaints;

    ExpenseTracker expenses;
    std::shared_ptr<Payroll> payroll;
    std::shared_ptr<WorkSchedule> schedule;
    std::shared_ptr<SalesReport> salesReport;

    std::shared_ptr<Scanner> scanner;
    std::shared_ptr<Scales> scales;
    std::shared_ptr<Refrigerator> fridge;

    std::vector<std::shared_ptr<License>> licenses;
    std::vector<std::shared_ptr<Notification>> notifications;
};

void printHeader(const std::string& title) {
    std::cout << "\n===== " << title << " =====\n";
}

void printSeparator() {
    std::cout << "----------------------------------------\n";
}

std::string today() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    char buffer[11];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", local);
    return std::string(buffer);
}

std::string formatMoney(double value) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << value << " RUB";
    return oss.str();
}

std::string readString(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 0;
        }
        std::size_t start = 0;
        while (start < line.size() && std::isspace(static_cast<unsigned char>(line[start]))) {
            ++start;
        }
        if (start >= line.size()) {
            std::cout << "Пустой ввод. Повторите.\n";
            continue;
        }
        try {
            std::size_t pos = 0;
            int value = std::stoi(line.substr(start), &pos);
            std::size_t tail = start + pos;
            while (tail < line.size() && std::isspace(static_cast<unsigned char>(line[tail]))) {
                ++tail;
            }
            if (tail != line.size()) {
                std::cout << "Некорректный ввод. Введите целое число.\n";
                continue;
            }
            return value;
        } catch (const std::exception&) {
            std::cout << "Некорректный ввод. Введите целое число.\n";
        }
    }
}

double readDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 0.0;
        }
        std::size_t start = 0;
        while (start < line.size() && std::isspace(static_cast<unsigned char>(line[start]))) {
            ++start;
        }
        if (start >= line.size()) {
            std::cout << "Пустой ввод. Повторите.\n";
            continue;
        }
        try {
            std::size_t pos = 0;
            double value = std::stod(line.substr(start), &pos);
            std::size_t tail = start + pos;
            while (tail < line.size() && std::isspace(static_cast<unsigned char>(line[tail]))) {
                ++tail;
            }
            if (tail != line.size()) {
                std::cout << "Некорректный ввод. Введите число.\n";
                continue;
            }
            return value;
        } catch (const std::exception&) {
            std::cout << "Некорректный ввод. Введите число.\n";
        }
    }
}

int readMenuChoice(int min, int max) {
    while (true) {
        int value = readInt("Ваш выбор: ");
        if (value < min || value > max) {
            std::cout << "Введите число от " << min << " до " << max << ".\n";
            continue;
        }
        return value;
    }
}

void pause() {
    std::cout << "Нажмите Enter для продолжения...";
    std::string line;
    std::getline(std::cin, line);
}

std::shared_ptr<Product> selectProduct(AppState& state) {
    if (state.products.empty()) {
        std::cout << "Каталог пуст.\n";
        return nullptr;
    }
    printHeader("Выбор товара");
    for (std::size_t i = 0; i < state.products.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << state.products[i]->getName()
                  << " (" << formatMoney(state.products[i]->getFinalPrice()) << ")\n";
    }
    int index = readMenuChoice(1, static_cast<int>(state.products.size()));
    return state.products[static_cast<std::size_t>(index - 1)];
}

std::shared_ptr<Customer> selectCustomer(AppState& state) {
    if (state.customers.empty()) {
        std::cout << "Покупателей нет.\n";
        return nullptr;
    }
    printHeader("Выбор покупателя");
    for (std::size_t i = 0; i < state.customers.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << state.customers[i]->getFullName() << "\n";
    }
    int index = readMenuChoice(1, static_cast<int>(state.customers.size()));
    return state.customers[static_cast<std::size_t>(index - 1)];
}

std::shared_ptr<Employee> selectEmployee(AppState& state) {
    if (state.employees.empty()) {
        std::cout << "Сотрудников нет.\n";
        return nullptr;
    }
    printHeader("Выбор сотрудника");
    for (std::size_t i = 0; i < state.employees.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << state.employees[i]->describe() << "\n";
    }
    int index = readMenuChoice(1, static_cast<int>(state.employees.size()));
    return state.employees[static_cast<std::size_t>(index - 1)];
}

std::shared_ptr<StorageZone> selectStorageZone(AppState& state) {
    if (state.zones.empty()) {
        std::cout << "Зон хранения нет.\n";
        return nullptr;
    }
    printHeader("Выбор зоны хранения");
    for (std::size_t i = 0; i < state.zones.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << state.zones[i]->getName()
                  << " (" << state.zones[i]->getUsedSpace() << "/"
                  << state.zones[i]->getCapacity() << ")\n";
    }
    int index = readMenuChoice(1, static_cast<int>(state.zones.size()));
    return state.zones[static_cast<std::size_t>(index - 1)];
}

std::shared_ptr<LoyaltyCard> selectLoyaltyCard(AppState& state) {
    if (state.loyaltyCards.empty()) {
        std::cout << "Карт лояльности нет.\n";
        return nullptr;
    }
    printHeader("Выбор карты лояльности");
    for (std::size_t i = 0; i < state.loyaltyCards.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << state.loyaltyCards[i]->getNumber()
                  << " (" << state.loyaltyCards[i]->getPoints() << " баллов)\n";
    }
    int index = readMenuChoice(1, static_cast<int>(state.loyaltyCards.size()));
    return state.loyaltyCards[static_cast<std::size_t>(index - 1)];
}

void showException(const std::exception& error) {
    std::cout << "[ОШИБКА] " << error.what() << "\n";
}

template <typename Function>
void safe(const std::string& context, Function action) {
    try {
        action();
    } catch (const MarketException& error) {
        std::cout << "[MarketException] " << context << ": " << error.what() << "\n";
    } catch (const std::exception& error) {
        std::cout << "[std::exception] " << context << ": " << error.what() << "\n";
    }
}

void seedDemoData(AppState& state) {
    state.storeAddress = std::make_shared<Address>("Москва", "Ленина", "1");
    state.supplierAddress = std::make_shared<Address>("Санкт-Петербург", "Невский", "10");
    state.deliveryAddress = std::make_shared<Address>("Москва", "Тверская", "5");

    state.store = std::make_shared<Store>("Минимаркет", state.storeAddress);
    state.warehouse = std::make_shared<Warehouse>(state.storeAddress, 100);
    state.store->setWarehouse(state.warehouse);

    auto dryZone = std::make_shared<StorageZone>("Сухой склад", 50);
    auto coldZone = std::make_shared<StorageZone>("Холодильный склад", 30);
    state.warehouse->addZone(dryZone);
    state.warehouse->addZone(coldZone);
    state.zones.push_back(dryZone);
    state.zones.push_back(coldZone);

    auto groceries = std::make_shared<ProductCategory>("Бакалея", "Сыпучие и базовые продукты");
    auto drinks = std::make_shared<ProductCategory>("Напитки", "Вода, соки, газировка");
    auto dairy = std::make_shared<ProductCategory>("Молочное", "Молоко и кисломолочные продукты");
    state.categories.push_back(groceries);
    state.categories.push_back(drinks);
    state.categories.push_back(dairy);

    auto brandTasty = std::make_shared<Brand>("Вкусно", "Россия");
    auto brandFresh = std::make_shared<Brand>("Фреш", "Беларусь");
    state.brands.push_back(brandTasty);
    state.brands.push_back(brandFresh);

    state.supplier = std::make_shared<Supplier>("ПоставщикПлюс", state.supplierAddress);

    auto addProduct = [&state](const std::string& name, const std::string& code,
                               std::shared_ptr<ProductCategory> category,
                               std::shared_ptr<Brand> brand, double price) {
        auto barcode = std::make_shared<Barcode>(code, "EAN-13");
        auto product = std::make_shared<Product>(name, barcode, category);
        product->setPrice(std::make_shared<Price>(price, "RUB"));
        product->setSupplier(state.supplier);
        category->addProduct(product);
        brand->addProduct(product);
        state.store->addProduct(product);
        state.products.push_back(product);
        return product;
    };

    addProduct("Молоко 3.2%", "4600000000011", dairy, brandFresh, 89.90);
    addProduct("Кефир 1%", "4600000000028", dairy, brandFresh, 74.50);
    addProduct("Хлеб бородинский", "4600000000035", groceries, brandTasty, 45.00);
    addProduct("Гречка 900г", "4600000000042", groceries, brandTasty, 120.00);
    addProduct("Вода 1.5л", "4600000000059", drinks, brandTasty, 39.90);
    addProduct("Сок апельсиновый", "4600000000066", drinks, brandFresh, 149.00);

    state.cashier = std::make_shared<Cashier>("Анна", "Иванова", "E001");
    state.manager = std::make_shared<Manager>("Пётр", "Смирнов", "E002", "Торговый зал");
    state.director = std::make_shared<StoreDirector>("Ольга", "Кузнецова", "E003");
    state.worker = std::make_shared<WarehouseWorker>("Иван", "Петров", "E004");
    state.employees.push_back(state.cashier);
    state.employees.push_back(state.manager);
    state.employees.push_back(state.director);
    state.employees.push_back(state.worker);
    for (const auto& employee : state.employees) {
        state.store->addEmployee(employee);
    }

    auto customerOne = std::make_shared<Customer>("Сергей", "Соколов", "+79001112233");
    auto customerTwo = std::make_shared<Customer>("Мария", "Орлова", "+79004445566");
    state.customers.push_back(customerOne);
    state.customers.push_back(customerTwo);

    state.cashRegister = std::make_shared<CashRegister>("KASSA-1", state.store);
    state.cashRegister->setCashier(state.cashier);
    state.store->addCashRegister(state.cashRegister);

    state.card = std::make_shared<BankCard>("4111111111111111", customerOne, "12/29");

    state.loyaltyProgram = std::make_shared<LoyaltyProgram>("Клуб Минимаркет", 0.05);
    auto loyaltyCard = std::make_shared<LoyaltyCard>("LC-0001", customerOne);
    loyaltyCard->setProgram(state.loyaltyProgram);
    state.loyaltyProgram->registerCard(loyaltyCard);
    state.loyaltyCards.push_back(loyaltyCard);
    customerOne->setLoyaltyCard(loyaltyCard);

    state.licenses.push_back(std::make_shared<License>("LIC-001", "Торговая", "2099-12-31"));
    state.licenses.push_back(std::make_shared<License>("LIC-002", "Санитарная", "2099-06-30"));

    state.expenses.addExpense(std::make_shared<Expense>("Аренда помещения", 120000.0, "Аренда"));
    state.expenses.addExpense(std::make_shared<Expense>("Электроэнергия", 18000.0, "Коммунальные"));

    state.payroll = std::make_shared<Payroll>("2026-11");
    state.schedule = std::make_shared<WorkSchedule>("2026-11-16");
    state.salesReport = std::make_shared<SalesReport>(state.store, "2026-11");

    state.scanner = std::make_shared<Scanner>("Сканер штрихкодов", "SC-0001");
    state.scanner->setConnected(true);
    state.scales = std::make_shared<Scales>("Весы напольные", "SC-0002", 15.0);
    state.fridge = std::make_shared<Refrigerator>("Холодильник витринный", "FR-0001", 4.0);

    auto milk = state.products[0];
    auto bread = state.products[2];
    state.warehouse->addStock(std::make_shared<StockItem>(milk, 40, "2099-01-01"));
    state.warehouse->addStock(std::make_shared<StockItem>(bread, 25, "2099-01-01"));
    dryZone->addItem(state.warehouse->getStock().back());
}

void mainMenu(AppState& state);
void roleMenu(AppState& state);
void cashierMenu(AppState& state);
void warehouseMenu(AppState& state);
void managerMenu(AppState& state);
void directorMenu(AppState& state);
void supplierMenu(AppState& state);
void customerMenu(AppState& state);
void catalogMenu(AppState& state);
void reportsMenu(AppState& state);
void exceptionsMenu(AppState& state);

void mainMenu(AppState& state) {
    while (true) {
        printHeader("ГЛАВНОЕ МЕНЮ");
        std::cout << "1. Войти как сотрудник\n";
        std::cout << "2. Войти как покупатель\n";
        std::cout << "3. Справочники\n";
        std::cout << "4. Отчёты и аналитика\n";
        std::cout << "5. Демонстрация исключений\n";
        std::cout << "0. Выход\n";
        int choice = readMenuChoice(0, 5);
        if (choice == 0) {
            std::cout << "До свидания!\n";
            return;
        }
        switch (choice) {
            case 1:
                roleMenu(state);
                break;
            case 2:
                customerMenu(state);
                break;
            case 3:
                catalogMenu(state);
                break;
            case 4:
                reportsMenu(state);
                break;
            case 5:
                exceptionsMenu(state);
                break;
            default:
                break;
        }
    }
}

void roleMenu(AppState& state) {
    while (true) {
        printHeader("ВЫБОР РОЛИ СОТРУДНИКА");
        std::cout << "1. Кассир\n";
        std::cout << "2. Кладовщик\n";
        std::cout << "3. Менеджер\n";
        std::cout << "4. Директор\n";
        std::cout << "5. Поставщик\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 5);
        switch (choice) {
            case 1:
                cashierMenu(state);
                break;
            case 2:
                warehouseMenu(state);
                break;
            case 3:
                managerMenu(state);
                break;
            case 4:
                directorMenu(state);
                break;
            case 5:
                supplierMenu(state);
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

void cashierMenu(AppState& state) {
    while (true) {
        printHeader("МЕНЮ КАССИРА");
        std::cout << "1. Открыть смену\n";
        std::cout << "2. Новая продажа\n";
        std::cout << "3. Взвешивание и сканирование\n";
        std::cout << "4. Оплатить наличными\n";
        std::cout << "5. Оплатить картой\n";
        std::cout << "6. Провести через кассу\n";
        std::cout << "7. Оформить возврат\n";
        std::cout << "8. Онлайн-заказ\n";
        std::cout << "9. Выдать бонусы\n";
        std::cout << "10. Закрыть смену\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 10);
        switch (choice) {
            case 1:
                safe("Открытие смены", [&state]() {
                    state.cashier->openShift();
                    state.cashRegister->open();
                    std::cout << "Смена открыта: " << (state.cashier->isShiftActive() ? "да" : "нет")
                              << ", касса открыта: " << (state.cashRegister->isOpen() ? "да" : "нет") << "\n";
                });
                pause();
                break;
            case 2:
                safe("Новая продажа", [&state]() {
                    auto customer = selectCustomer(state);
                    if (!customer) {
                        return;
                    }
                    auto receipt = std::make_shared<Receipt>(customer, state.cashier);
                    while (true) {
                        std::string code = readString("Штрихкод (пусто - завершить): ");
                        if (code.empty()) {
                            break;
                        }
                        Barcode probe(code, "EAN-13");
                        if (!probe.isValid()) {
                            throw InvalidBarcodeException(code);
                        }
                        auto product = state.store->findProductByBarcode(code);
                        if (!product) {
                            throw ProductNotFoundException(code);
                        }
                        int quantity = readInt("Количество: ");
                        if (quantity <= 0) {
                            throw InvalidQuantityException(quantity);
                        }
                        auto item = std::make_shared<ReceiptItem>(product, quantity, product->getFinalPrice());
                        receipt->addItem(item);
                        std::cout << item->describe() << "\n";
                    }
                    state.currentReceipt = receipt;
                    std::cout << "Итого по чеку: " << formatMoney(receipt->calculateTotal()) << "\n";
                });
                pause();
                break;
            case 3:
                safe("Взвешивание и сканирование", [&state]() {
                    double weight = readDouble("Вес товара (кг): ");
                    std::cout << "Взвешено: " << state.scales->weigh(weight)
                              << " кг, перегруз: " << (state.scales->isOverloaded(weight) ? "да" : "нет") << "\n";
                    auto product = selectProduct(state);
                    if (product && product->getBarcode()) {
                        std::cout << "Отсканирован код: " << state.scanner->scan(*product->getBarcode()) << "\n";
                        std::cout << "Всего сканирований: " << state.scanner->getScanCount() << "\n";
                    }
                });
                pause();
                break;
            case 4:
                safe("Оплата наличными", [&state]() {
                    if (!state.currentReceipt) {
                        std::cout << "Сначала создайте продажу (пункт 2).\n";
                        return;
                    }
                    double amount = state.currentReceipt->calculateTotal();
                    double cashGiven = readDouble("Внесено наличных: ");
                    auto payment = std::make_shared<CashPayment>(amount, state.currentReceipt, cashGiven);
                    std::cout << "Достаточно средств: " << (payment->isEnough() ? "да" : "нет") << "\n";
                    payment->process();
                    state.currentPayment = payment;
                    std::cout << "Оплата успешна: " << (payment->isSuccessful() ? "да" : "нет")
                              << ", сдача: " << formatMoney(payment->calculateChange()) << "\n";
                });
                pause();
                break;
            case 5:
                safe("Оплата картой", [&state]() {
                    if (!state.currentReceipt) {
                        std::cout << "Сначала создайте продажу (пункт 2).\n";
                        return;
                    }
                    double amount = state.currentReceipt->calculateTotal();
                    auto payment = std::make_shared<CardPayment>(amount, state.currentReceipt, state.card);
                    payment->process();
                    state.currentPayment = payment;
                    auto method = std::make_shared<PaymentMethod>("Банковская карта", true);
                    std::cout << "Способ: " << method->describe()
                              << ", авторизация: " << (method->authorize() ? "успешна" : "отклонена") << "\n";
                    std::cout << "Карта: " << payment->getMaskedNumber()
                              << ", оплата: " << (payment->isSuccessful() ? "успешна" : "нет") << "\n";
                });
                pause();
                break;
            case 6:
                safe("Проведение через кассу", [&state]() {
                    if (!state.currentPayment || !state.currentReceipt) {
                        std::cout << "Сначала оплатите покупку (пункты 4 или 5).\n";
                        return;
                    }
                    auto transaction = std::make_shared<Transaction>(state.currentPayment, state.cashRegister, today());
                    transaction->commit();
                    state.currentReceipt->close();
                    if (state.currentReceipt->getCustomer()) {
                        state.currentReceipt->getCustomer()->addPurchase(state.currentReceipt);
                    }
                    state.receipts.push_back(state.currentReceipt);
                    state.transactions.push_back(transaction);
                    state.salesReport->addReceipt(state.currentReceipt);
                    std::cout << "Транзакция проведена: " << (transaction->isCommitted() ? "да" : "нет")
                              << ", баланс кассы: " << formatMoney(state.cashRegister->getBalance()) << "\n";
                });
                pause();
                break;
            case 7:
                safe("Оформление возврата", [&state]() {
                    if (state.receipts.empty()) {
                        std::cout << "Нет чеков для возврата.\n";
                        return;
                    }
                    auto receipt = state.receipts.back();
                    std::string reason = readString("Причина возврата: ");
                    auto refund = std::make_shared<Return>(receipt, reason);
                    for (const auto& item : receipt->getItems()) {
                        refund->addItem(item);
                    }
                    std::cout << "Окно возврата допустимо: " << (refund->validateReturnWindow() ? "да" : "нет") << "\n";
                    std::cout << "Сумма возврата: " << formatMoney(refund->getRefundAmount()) << "\n";
                });
                pause();
                break;
            case 8:
                safe("Онлайн-заказ", [&state]() {
                    auto customer = selectCustomer(state);
                    if (!customer) {
                        return;
                    }
                    auto basket = std::make_shared<Basket>(customer);
                    if (!state.products.empty()) {
                        auto product = state.products.front();
                        basket->addItem(std::make_shared<ReceiptItem>(product, 1, product->getFinalPrice()));
                    }
                    auto order = std::make_shared<OnlineOrder>(customer, basket, state.deliveryAddress);
                    order->place();
                    order->setPaymentMethod(std::make_shared<PaymentMethod>("Онлайн-оплата", true));
                    std::cout << order->track() << "\n";
                    std::cout << "Адрес доставки: " << order->getDeliveryAddress()->getFullAddress() << "\n";
                });
                pause();
                break;
            case 9:
                safe("Начисление бонусов", [&state]() {
                    auto card = selectLoyaltyCard(state);
                    if (!card) {
                        return;
                    }
                    double amount = readDouble("Сумма покупки для бонусов: ");
                    card->accruePoints(amount);
                    std::cout << "Начислено: " << state.loyaltyProgram->calculatePoints(amount)
                              << " баллов, всего: " << card->getPoints()
                              << ", уровень: " << card->getLevel() << "\n";
                });
                pause();
                break;
            case 10:
                safe("Закрытие смены", [&state]() {
                    state.cashier->closeShift();
                    state.cashRegister->close();
                    std::cout << "Смена закрыта: " << (state.cashier->isShiftActive() ? "нет" : "да")
                              << ", касса закрыта: " << (state.cashRegister->isOpen() ? "нет" : "да") << "\n";
                    std::cout << "Обработано кассиром: " << formatMoney(state.cashier->getTotalProcessed()) << "\n";
                });
                pause();
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

void warehouseMenu(AppState& state) {
    while (true) {
        printHeader("МЕНЮ КЛАДОВЩИКА");
        std::cout << "1. Принять поставку\n";
        std::cout << "2. Разместить товар на складе\n";
        std::cout << "3. Зарезервировать товар\n";
        std::cout << "4. Инвентаризация\n";
        std::cout << "5. Проверить сроки годности\n";
        std::cout << "6. Оборудование склада\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 6);
        switch (choice) {
            case 1:
                safe("Приём поставки", [&state]() {
                    auto delivery = std::make_shared<Delivery>(state.supplier, state.warehouse, today());
                    int count = readInt("Сколько позиций в поставке? ");
                    double totalCost = 0.0;
                    for (int i = 0; i < count; ++i) {
                        auto product = selectProduct(state);
                        if (!product) {
                            break;
                        }
                        int quantity = readInt("Количество: ");
                        double unitCost = readDouble("Цена за единицу: ");
                        auto item = std::make_shared<DeliveryItem>(product, quantity, unitCost);
                        delivery->addItem(item);
                        totalCost += item->getTotalCost();
                        auto batch = std::make_shared<Batch>(product, quantity, today());
                        std::cout << "Партия " << product->getName() << ": стоимость "
                                  << formatMoney(batch->getTotalCost())
                                  << ", пуста: " << (batch->isDepleted() ? "да" : "нет") << "\n";
                    }
                    delivery->complete();
                    state.worker->receiveDelivery(delivery);
                    std::cout << "Поставка завершена: " << (delivery->isCompleted() ? "да" : "нет")
                              << ", сумма: " << formatMoney(totalCost) << "\n";
                });
                pause();
                break;
            case 2:
                safe("Размещение товара", [&state]() {
                    auto product = selectProduct(state);
                    if (!product) {
                        return;
                    }
                    int quantity = readInt("Количество: ");
                    std::string expiry = readString("Срок годности (YYYY-MM-DD): ");
                    auto item = std::make_shared<StockItem>(product, quantity, expiry);
                    state.worker->placeStock(state.warehouse);
                    if (!state.warehouse->addStock(item)) {
                        throw WarehouseCapacityException(state.warehouse->getCapacity());
                    }
                    auto zone = selectStorageZone(state);
                    if (zone && !zone->addItem(item)) {
                        throw WarehouseCapacityException(zone->getCapacity());
                    }
                    std::cout << "Товар размещён. Всего на складе: " << state.warehouse->getTotalQuantity() << " ед.\n";
                });
                pause();
                break;
            case 3:
                safe("Резервирование товара", [&state]() {
                    auto product = selectProduct(state);
                    if (!product) {
                        return;
                    }
                    int quantity = readInt("Количество к резерву: ");
                    if (!state.warehouse->reserveStock(product, quantity)) {
                        throw OutOfStockException(product->getName());
                    }
                    std::cout << "Резерв выполнен. Остаток на складе: " << state.warehouse->getTotalQuantity() << " ед.\n";
                });
                pause();
                break;
            case 4:
                safe("Инвентаризация", [&state]() {
                    auto inventory = std::make_shared<Inventory>(state.warehouse, "");
                    inventory->performCheck();
                    for (const auto& item : state.warehouse->getStock()) {
                        int actual = item->getQuantity();
                        inventory->addRecord(std::make_shared<InventoryRecord>(item, actual, actual));
                    }
                    auto report = std::make_shared<InventoryReport>(state.warehouse, today());
                    report->generate(inventory);
                    std::cout << "Дата проверки: " << inventory->getLastCheckDate() << "\n";
                    std::cout << "Записей: " << inventory->getRecords().size()
                              << ", расхождений: " << inventory->findDiscrepancies().size() << "\n";
                    std::cout << "Всего единиц: " << report->totalQuantity()
                              << ", дефицит (<5): " << report->findShortages(5).size() << "\n";
                });
                pause();
                break;
            case 5:
                safe("Проверка сроков годности", [&state]() {
                    if (state.warehouse->getStock().empty()) {
                        std::cout << "Склад пуст.\n";
                        return;
                    }
                    for (const auto& item : state.warehouse->getStock()) {
                        if (item->isExpired()) {
                            throw ExpiredProductException(item->getProduct() ? item->getProduct()->getName() : "товар");
                        }
                    }
                    std::cout << "Просроченных товаров не найдено.\n";
                });
                pause();
                break;
            case 6:
                safe("Оборудование склада", [&state]() {
                    double temperature = readDouble("Температура холодильника: ");
                    if (!state.fridge->setTemperature(temperature)) {
                        std::cout << "Температура вне допустимого диапазона, значение не изменено.\n";
                    }
                    state.fridge->turnOn();
                    std::cout << "Температура: " << state.fridge->getTemperature()
                              << " °C, безопасно: " << (state.fridge->isTemperatureSafe() ? "да" : "нет")
                              << ", работает: " << (state.fridge->isOperational() ? "да" : "нет") << "\n";
                    double weight = readDouble("Вес для весов (кг): ");
                    std::cout << "Взвешено: " << state.scales->weigh(weight)
                              << " кг, перегруз: " << (state.scales->isOverloaded(weight) ? "да" : "нет") << "\n";
                });
                pause();
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

void managerMenu(AppState& state) {
    while (true) {
        printHeader("МЕНЮ МЕНЕДЖЕРА");
        std::cout << "1. Скидка на товар\n";
        std::cout << "2. Создать акцию\n";
        std::cout << "3. Одобрить скидку\n";
        std::cout << "4. График смен\n";
        std::cout << "5. Подчинённые\n";
        std::cout << "6. Категории и бренды\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 6);
        switch (choice) {
            case 1:
                safe("Скидка на товар", [&state]() {
                    auto product = selectProduct(state);
                    if (!product) {
                        return;
                    }
                    double percent = readDouble("Процент скидки: ");
                    auto discount = std::make_shared<Discount>(percent, today(), "2099-12-31");
                    std::cout << "Скидка активна: " << (discount->isActive() ? "да" : "нет") << "\n";
                    product->applyDiscount(percent);
                    if (product->getPrice()) {
                        product->getPrice()->applyDiscount(discount);
                    }
                    state.discounts.push_back(discount);
                    std::cout << "Новая цена товара: " << formatMoney(product->getFinalPrice()) << "\n";
                });
                pause();
                break;
            case 2:
                safe("Создание акции", [&state]() {
                    std::string title = readString("Название акции: ");
                    auto promotion = std::make_shared<Promotion>(title);
                    auto product = selectProduct(state);
                    if (!product) {
                        return;
                    }
                    std::string condition = readString("Условие (>=, >, <=, <, ==): ");
                    double value = readDouble("Пороговое значение: ");
                    auto rule = std::make_shared<PromotionRule>(condition, value);
                    promotion->addRule(rule);
                    promotion->addProduct(product);
                    state.promotions.push_back(promotion);
                    std::cout << "Правило: " << rule->describe()
                              << ", срабатывает для суммы 1000: " << (rule->matches(1000.0) ? "да" : "нет") << "\n";
                    std::cout << "Товар участвует в акции: " << (promotion->isApplicable(product) ? "да" : "нет") << "\n";
                });
                pause();
                break;
            case 3:
                safe("Одобрение скидки", [&state]() {
                    double percent = readDouble("Процент скидки: ");
                    std::cout << (state.manager->approveDiscount(percent) ? "Скидка одобрена" : "Скидка отклонена") << "\n";
                });
                pause();
                break;
            case 4:
                safe("График смен", [&state]() {
                    auto employee = selectEmployee(state);
                    if (!employee) {
                        return;
                    }
                    std::string start = readString("Начало смены (HH:MM): ");
                    std::string end = readString("Конец смены (HH:MM): ");
                    auto shift = std::make_shared<Shift>(employee, start, end);
                    for (const auto& existing : state.schedule->shiftsFor(employee)) {
                        if (existing->overlapsWith(*shift)) {
                            throw ShiftConflictException(employee->getEmployeeId());
                        }
                    }
                    state.schedule->addShift(shift);
                    std::cout << "Смена добавлена, длительность: " << shift->duration() << " ч\n";
                });
                pause();
                break;
            case 5:
                safe("Подчинённые", [&state]() {
                    auto employee = selectEmployee(state);
                    if (!employee) {
                        return;
                    }
                    state.manager->addSubordinate(employee);
                    std::string newPosition = readString("Новая должность: ");
                    employee->promote(newPosition);
                    std::cout << employee->describe() << "\n";
                    std::cout << "Подчинённых у менеджера: " << state.manager->getSubordinates().size() << "\n";
                });
                pause();
                break;
            case 6:
                safe("Категории и бренды", [&state]() {
                    for (const auto& category : state.categories) {
                        std::cout << "Категория " << category->getName() << ": "
                                  << category->countProducts() << " товаров\n";
                    }
                    for (const auto& brand : state.brands) {
                        std::cout << "Бренд " << brand->getName() << " (" << brand->getCountry() << "): "
                                  << brand->getProductCount() << " товаров\n";
                    }
                    auto product = selectProduct(state);
                    if (product && product->getCategory()) {
                        product->getCategory()->addProduct(product);
                        std::cout << "Товар закреплён за категорией " << product->getCategory()->getName() << "\n";
                    }
                });
                pause();
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

void directorMenu(AppState& state) {
    while (true) {
        printHeader("МЕНЮ ДИРЕКТОРА");
        std::cout << "1. Бюджет магазина\n";
        std::cout << "2. Отчёт продаж\n";
        std::cout << "3. Расходы\n";
        std::cout << "4. Зарплаты\n";
        std::cout << "5. Открыть филиал\n";
        std::cout << "6. Лицензии\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 6);
        switch (choice) {
            case 1:
                safe("Бюджет магазина", [&state]() {
                    double budget = readDouble("Новый бюджет: ");
                    state.director->setBudget(budget);
                    std::cout << "Бюджет установлен: " << formatMoney(state.director->getBudget()) << "\n";
                });
                pause();
                break;
            case 2:
                safe("Отчёт продаж", [&state]() {
                    state.director->reviewSalesReport(state.salesReport);
                    std::cout << "Чеков: " << state.salesReport->getReceipts().size()
                              << ", выручка: " << formatMoney(state.salesReport->calculateRevenue())
                              << ", средний чек: " << formatMoney(state.salesReport->averageCheck()) << "\n";
                });
                pause();
                break;
            case 3:
                safe("Расходы", [&state]() {
                    std::string description = readString("Описание расхода: ");
                    double amount = readDouble("Сумма: ");
                    std::string category = readString("Категория: ");
                    auto expense = std::make_shared<Expense>(description, amount, category);
                    state.expenses.addExpense(expense);
                    std::cout << expense->summarize()
                              << ", корректно: " << (expense->isValid() ? "да" : "нет") << "\n";
                    std::cout << "Итого расходов: " << formatMoney(state.expenses.getTotal())
                              << ", в категории: " << state.expenses.filterByCategory(category).size() << "\n";
                });
                pause();
                break;
            case 4:
                safe("Зарплаты", [&state]() {
                    auto employee = selectEmployee(state);
                    if (!employee) {
                        return;
                    }
                    double baseAmount = readDouble("Оклад: ");
                    double bonus = readDouble("Надбавка %: ");
                    auto salary = std::make_shared<Salary>(employee, baseAmount);
                    salary->applyBonus(bonus);
                    state.payroll->addSalary(salary);
                    std::cout << employee->describe() << ": на руки "
                              << formatMoney(salary->calculateNet()) << "\n";
                    std::cout << "Фонд оплаты за период: " << formatMoney(state.payroll->calculateTotal()) << "\n";
                });
                pause();
                break;
            case 5:
                safe("Открытие филиала", [&state]() {
                    std::string name = readString("Название филиала: ");
                    auto branch = std::make_shared<StoreBranch>(name, state.storeAddress, state.store);
                    branch->open();
                    state.branches.push_back(branch);
                    std::cout << branch->getFullName() << " открыт: " << (branch->isOpen() ? "да" : "нет") << "\n";
                });
                pause();
                break;
            case 6:
                safe("Лицензии", [&state]() {
                    for (const auto& license : state.licenses) {
                        std::cout << license->getType() << " " << license->getNumber()
                                  << ": " << (license->isValid(today()) ? "действует" : "истекла")
                                  << " до " << license->getExpiryDate() << "\n";
                    }
                    if (!state.licenses.empty()) {
                        state.licenses.front()->renew("2099-12-31");
                        std::cout << "Лицензия продлена до " << state.licenses.front()->getExpiryDate() << "\n";
                    }
                });
                pause();
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

void supplierMenu(AppState& state) {
    while (true) {
        printHeader("МЕНЮ ПОСТАВЩИКА");
        std::cout << "1. Товары поставщика\n";
        std::cout << "2. Оформить поставку\n";
        std::cout << "3. Контракт\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 3);
        switch (choice) {
            case 1:
                safe("Товары поставщика", [&state]() {
                    auto product = selectProduct(state);
                    if (!product) {
                        return;
                    }
                    state.supplier->addProduct(product);
                    std::cout << "Товаров у поставщика: " << state.supplier->getSuppliedProducts().size() << "\n";
                });
                pause();
                break;
            case 2:
                safe("Оформление поставки", [&state]() {
                    auto product = selectProduct(state);
                    if (!product) {
                        return;
                    }
                    int quantity = readInt("Количество: ");
                    state.supplier->deliver(product, quantity);
                    auto batch = std::make_shared<Batch>(product, quantity, today());
                    std::cout << "Поставка оформлена. Стоимость партии: "
                              << formatMoney(batch->getTotalCost())
                              << ", партия пуста: " << (batch->isDepleted() ? "да" : "нет") << "\n";
                });
                pause();
                break;
            case 3:
                safe("Контракт с поставщиком", [&state]() {
                    std::string expiry = readString("Дата окончания контракта (YYYY-MM-DD): ");
                    auto contract = std::make_shared<SupplierContract>(state.supplier, state.store, expiry);
                    if (contract->isExpired()) {
                        throw SupplierContractExpiredException(state.supplier->getCompanyName());
                    }
                    std::cout << "Контракт действует до " << contract->getExpiryDate() << "\n";
                });
                pause();
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

void customerMenu(AppState& state) {
    while (true) {
        printHeader("МЕНЮ ПОКУПАТЕЛЯ");
        std::cout << "1. Каталог товаров\n";
        std::cout << "2. Найти товар по штрихкоду\n";
        std::cout << "3. Корзина\n";
        std::cout << "4. Оплатить покупку\n";
        std::cout << "5. Карта лояльности\n";
        std::cout << "6. Банковская карта\n";
        std::cout << "7. Оставить отзыв\n";
        std::cout << "8. Жалоба\n";
        std::cout << "9. Уведомления\n";
        std::cout << "10. Мои покупки\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 10);
        switch (choice) {
            case 1:
                safe("Каталог товаров", [&state]() {
                    for (const auto& product : state.products) {
                        std::cout << product->getName() << " - " << formatMoney(product->getFinalPrice())
                                  << (product->isAvailable() ? " [доступен]" : " [недоступен]");
                        if (product->getCategory()) {
                            std::cout << " / " << product->getCategory()->getName();
                        }
                        if (product->getSupplier()) {
                            std::cout << " / " << product->getSupplier()->getCompanyName();
                        }
                        std::cout << "\n";
                    }
                });
                pause();
                break;
            case 2:
                safe("Поиск по штрихкоду", [&state]() {
                    std::string code = readString("Штрихкод: ");
                    auto product = state.store->findProductByBarcode(code);
                    if (!product) {
                        throw ProductNotFoundException(code);
                    }
                    std::cout << product->getName() << " - " << formatMoney(product->getFinalPrice()) << "\n";
                });
                pause();
                break;
            case 3:
                safe("Корзина", [&state]() {
                    auto customer = selectCustomer(state);
                    if (!customer) {
                        return;
                    }
                    auto basket = std::make_shared<Basket>(customer);
                    int count = readInt("Сколько товаров добавить? ");
                    for (int i = 0; i < count; ++i) {
                        auto product = selectProduct(state);
                        if (!product) {
                            break;
                        }
                        int quantity = readInt("Количество: ");
                        auto item = std::make_shared<ReceiptItem>(product, quantity, product->getFinalPrice());
                        double discount = readDouble("Скидка на позицию %: ");
                        if (discount > 0.0) {
                            item->applyDiscount(discount);
                        }
                        basket->addItem(item);
                        std::cout << item->describe() << "\n";
                    }
                    state.currentBasket = basket;
                    std::cout << "Итого в корзине: " << formatMoney(basket->getTotal()) << "\n";
                });
                pause();
                break;
            case 4:
                safe("Оплата покупки", [&state]() {
                    if (!state.currentBasket) {
                        std::cout << "Сначала соберите корзину (пункт 3).\n";
                        return;
                    }
                    auto receipt = std::make_shared<Receipt>(state.currentBasket->getCustomer(), state.cashier);
                    for (const auto& item : state.currentBasket->getItems()) {
                        receipt->addItem(item);
                    }
                    double amount = receipt->calculateTotal();
                    std::cout << "К оплате: " << formatMoney(amount) << "\n";
                    int mode = readInt("Способ оплаты (1 - наличные, 2 - карта): ");
                    std::shared_ptr<Payment> payment;
                    if (mode == 1) {
                        double cashGiven = readDouble("Внесено наличных: ");
                        payment = std::make_shared<CashPayment>(amount, receipt, cashGiven);
                    } else {
                        payment = std::make_shared<CardPayment>(amount, receipt, state.card);
                    }
                    payment->process();
                    std::cout << "Оплата: " << (payment->isSuccessful() ? "успешна" : "нет") << "\n";
                });
                pause();
                break;
            case 5:
                safe("Карта лояльности", [&state]() {
                    std::string number = readString("Номер карты (пусто - выпустить новую): ");
                    std::shared_ptr<LoyaltyCard> card;
                    if (number.empty()) {
                        auto customer = selectCustomer(state);
                        if (!customer) {
                            return;
                        }
                        number = "LC-" + std::to_string(state.loyaltyCards.size() + 1);
                        card = std::make_shared<LoyaltyCard>(number, customer);
                        card->setProgram(state.loyaltyProgram);
                        state.loyaltyProgram->registerCard(card);
                        state.loyaltyCards.push_back(card);
                        customer->setLoyaltyCard(card);
                        std::cout << "Выпущена карта " << number << "\n";
                    } else {
                        card = state.loyaltyProgram->findCardByNumber(number);
                        if (!card) {
                            throw CustomerNotFoundException(number);
                        }
                    }
                    double amount = readDouble("Сумма покупки для начисления: ");
                    card->accruePoints(amount);
                    std::cout << "Баллы: " << card->getPoints() << ", уровень: " << card->getLevel() << "\n";
                    int redeem = readInt("Списать баллов: ");
                    std::cout << "Списание: " << (card->redeemPoints(redeem) ? "успешно" : "недостаточно баллов")
                              << ", остаток: " << card->getPoints() << "\n";
                });
                pause();
                break;
            case 6:
                safe("Банковская карта", [&state]() {
                    std::string number = readString("Номер карты: ");
                    std::string expiry = readString("Срок действия (MM/YY): ");
                    std::shared_ptr<Customer> holder = state.customers.empty() ? nullptr : state.customers.front();
                    auto card = std::make_shared<BankCard>(number, holder, expiry);
                    if (!card->isValid()) {
                        throw InvalidCardException(number);
                    }
                    std::cout << "Карта действительна, маска: " << card->getMaskedNumber() << "\n";
                });
                pause();
                break;
            case 7:
                safe("Отзыв", [&state]() {
                    auto customer = selectCustomer(state);
                    if (!customer) {
                        return;
                    }
                    auto product = selectProduct(state);
                    if (!product) {
                        return;
                    }
                    int rating = readInt("Оценка (1-5): ");
                    auto review = std::make_shared<Review>(customer, product, rating);
                    review->setText(readString("Текст отзыва: "));
                    bool published = review->publish();
                    state.reviews.push_back(review);
                    std::cout << review->summarize()
                              << ", опубликован: " << (published ? "да" : "нет") << "\n";
                });
                pause();
                break;
            case 8:
                safe("Жалоба", [&state]() {
                    auto customer = selectCustomer(state);
                    if (!customer) {
                        return;
                    }
                    std::string text = readString("Текст жалобы: ");
                    auto complaint = std::make_shared<Complaint>(customer, state.store, text);
                    state.complaints.push_back(complaint);
                    int resolve = readInt("Решить жалобу? (1 - да): ");
                    if (resolve == 1) {
                        complaint->resolve(readString("Решение: "));
                    }
                    std::cout << "Жалоба решена: " << (complaint->isResolved() ? "да" : "нет") << "\n";
                });
                pause();
                break;
            case 9:
                safe("Уведомления", [&state]() {
                    auto customer = selectCustomer(state);
                    if (!customer) {
                        return;
                    }
                    std::string message = readString("Текст уведомления: ");
                    std::string type = readString("Тип уведомления: ");
                    auto notification = std::make_shared<Notification>(message, type);
                    notification->setCustomer(customer);
                    bool sent = notification->send();
                    notification->markAsRead();
                    state.notifications.push_back(notification);
                    std::cout << "Отправлено: " << (sent ? "да" : "нет")
                              << ", прочитано: " << (notification->isRead() ? "да" : "нет") << "\n";
                });
                pause();
                break;
            case 10:
                safe("Мои покупки", [&state]() {
                    auto customer = selectCustomer(state);
                    if (!customer) {
                        return;
                    }
                    std::cout << "Покупок: " << customer->getPurchaseHistory().size()
                              << ", потрачено: " << formatMoney(customer->getTotalSpent()) << "\n";
                    if (customer->getLoyaltyCard()) {
                        std::cout << "Карта: " << customer->getLoyaltyCard()->getNumber()
                                  << " (" << customer->getLoyaltyCard()->getPoints() << " баллов)\n";
                    } else {
                        std::cout << "Карты лояльности нет.\n";
                    }
                });
                pause();
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

void catalogMenu(AppState& state) {
    while (true) {
        printHeader("СПРАВОЧНИКИ");
        std::cout << "1. Товары\n";
        std::cout << "2. Категории и бренды\n";
        std::cout << "3. Сотрудники\n";
        std::cout << "4. Филиалы и адреса\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 4);
        switch (choice) {
            case 1:
                safe("Список товаров", [&state]() {
                    for (const auto& product : state.products) {
                        std::cout << product->getName()
                                  << " | штрихкод: " << (product->getBarcode() ? product->getBarcode()->toString() : "-")
                                  << " | цена: " << formatMoney(product->getFinalPrice())
                                  << " | бренд: " << (product->getCategory() ? product->getCategory()->getName() : "-")
                                  << "\n";
                    }
                });
                pause();
                break;
            case 2:
                safe("Категории и бренды", [&state]() {
                    for (const auto& category : state.categories) {
                        std::cout << "Категория " << category->getName() << " (" << category->getDescription()
                                  << "): " << category->countProducts() << " товаров\n";
                    }
                    for (const auto& brand : state.brands) {
                        std::cout << "Бренд " << brand->getName() << " (" << brand->getCountry() << "): "
                                  << brand->getProductCount() << " товаров\n";
                    }
                });
                pause();
                break;
            case 3:
                safe("Сотрудники", [&state]() {
                    for (const auto& employee : state.employees) {
                        std::cout << employee->describe() << " (табельный номер " << employee->getEmployeeId() << ")\n";
                    }
                    std::cout << "Директор: " << state.director->describe() << "\n";
                });
                pause();
                break;
            case 4:
                safe("Филиалы и адреса", [&state]() {
                    std::cout << "Магазин: " << state.store->getName() << ", "
                              << state.store->getAddress()->getFullAddress()
                              << " (адрес корректен: " << (state.store->getAddress()->isValid() ? "да" : "нет") << ")\n";
                    for (const auto& branch : state.branches) {
                        std::cout << branch->getFullName() << ": "
                                  << branch->getAddress()->getFullAddress() << "\n";
                    }
                });
                pause();
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

void reportsMenu(AppState& state) {
    while (true) {
        printHeader("ОТЧЁТЫ И АНАЛИТИКА");
        std::cout << "1. Отчёт продаж\n";
        std::cout << "2. Отчёт по складу\n";
        std::cout << "3. Аналитика\n";
        std::cout << "4. Расходы и зарплаты\n";
        std::cout << "5. Лицензии\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 5);
        switch (choice) {
            case 1:
                safe("Отчёт продаж", [&state]() {
                    std::cout << "Период: " << state.salesReport->getPeriod()
                              << ", чеков: " << state.salesReport->getReceipts().size()
                              << ", выручка: " << formatMoney(state.salesReport->calculateRevenue())
                              << ", средний чек: " << formatMoney(state.salesReport->averageCheck()) << "\n";
                });
                pause();
                break;
            case 2:
                safe("Отчёт по складу", [&state]() {
                    auto inventory = std::make_shared<Inventory>(state.warehouse, today());
                    for (const auto& item : state.warehouse->getStock()) {
                        inventory->addRecord(std::make_shared<InventoryRecord>(item, item->getQuantity(), item->getQuantity()));
                    }
                    auto report = std::make_shared<InventoryReport>(state.warehouse, today());
                    report->generate(inventory);
                    std::cout << "Позиций: " << report->getItems().size()
                              << ", всего единиц: " << report->totalQuantity()
                              << ", дефицит (<10): " << report->findShortages(10).size() << "\n";
                });
                pause();
                break;
            case 3:
                safe("Аналитика", [&state]() {
                    auto inventory = std::make_shared<Inventory>(state.warehouse, today());
                    for (const auto& item : state.warehouse->getStock()) {
                        inventory->addRecord(std::make_shared<InventoryRecord>(item, item->getQuantity(), item->getQuantity()));
                    }
                    auto inventoryReport = std::make_shared<InventoryReport>(state.warehouse, today());
                    inventoryReport->generate(inventory);
                    auto analytics = std::make_shared<Analytics>(state.salesReport, inventoryReport);
                    analytics->setPeriod(today());
                    std::cout << analytics->summarize() << "\n";
                });
                pause();
                break;
            case 4:
                safe("Расходы и зарплаты", [&state]() {
                    std::cout << "Всего расходов: " << formatMoney(state.expenses.getTotal()) << "\n";
                    std::cout << "Фонд оплаты труда: " << formatMoney(state.payroll->calculateTotal()) << "\n";
                });
                pause();
                break;
            case 5:
                safe("Лицензии", [&state]() {
                    for (const auto& license : state.licenses) {
                        std::cout << license->getType() << " " << license->getNumber()
                                  << ": " << (license->isValid(today()) ? "действует" : "истекла")
                                  << " до " << license->getExpiryDate() << "\n";
                    }
                });
                pause();
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

void exceptionsMenu(AppState& state) {
    (void)state;
    while (true) {
        printHeader("ДЕМОНСТРАЦИЯ ИСКЛЮЧЕНИЙ");
        std::cout << "1. Неверный штрихкод\n";
        std::cout << "2. Товар не найден\n";
        std::cout << "3. Товар отсутствует в наличии\n";
        std::cout << "4. Переполнение склада\n";
        std::cout << "5. Просроченный товар\n";
        std::cout << "6. Недостаточно средств\n";
        std::cout << "7. Неверная банковская карта\n";
        std::cout << "8. Неверная скидка\n";
        std::cout << "9. Неверная цена\n";
        std::cout << "10. Неверное количество\n";
        std::cout << "11. Конфликт смен\n";
        std::cout << "12. Покупатель не найден\n";
        std::cout << "13. Сотрудник не найден\n";
        std::cout << "14. Истёк контракт с поставщиком\n";
        std::cout << "15. Общая ошибка магазина\n";
        std::cout << "0. Назад\n";
        int choice = readMenuChoice(0, 15);
        switch (choice) {
            case 1:
                safe("InvalidBarcodeException", []() { throw InvalidBarcodeException("12AB"); });
                pause();
                break;
            case 2:
                safe("ProductNotFoundException", []() { throw ProductNotFoundException("0000000000000"); });
                pause();
                break;
            case 3:
                safe("OutOfStockException", []() { throw OutOfStockException("Молоко 3.2%"); });
                pause();
                break;
            case 4:
                safe("WarehouseCapacityException", []() { throw WarehouseCapacityException(0); });
                pause();
                break;
            case 5:
                safe("ExpiredProductException", []() { throw ExpiredProductException("Кефир 1%"); });
                pause();
                break;
            case 6:
                safe("InsufficientPaymentException", []() { throw InsufficientPaymentException(100.0, 50.0); });
                pause();
                break;
            case 7:
                safe("InvalidCardException", []() { throw InvalidCardException("1234"); });
                pause();
                break;
            case 8:
                safe("InvalidDiscountException", []() { throw InvalidDiscountException(150.0); });
                pause();
                break;
            case 9:
                safe("InvalidPriceException", []() { throw InvalidPriceException(-1.0); });
                pause();
                break;
            case 10:
                safe("InvalidQuantityException", []() { throw InvalidQuantityException(-5); });
                pause();
                break;
            case 11:
                safe("ShiftConflictException", []() { throw ShiftConflictException("E001"); });
                pause();
                break;
            case 12:
                safe("CustomerNotFoundException", []() { throw CustomerNotFoundException("C-999"); });
                pause();
                break;
            case 13:
                safe("EmployeeNotFoundException", []() { throw EmployeeNotFoundException("E-999"); });
                pause();
                break;
            case 14:
                safe("SupplierContractExpiredException", []() { throw SupplierContractExpiredException("ПоставщикПлюс"); });
                pause();
                break;
            case 15:
                safe("MarketException", []() { throw MarketException("Общая ошибка магазина"); });
                pause();
                break;
            case 0:
                return;
            default:
                break;
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::cout << "Демонстрационная программа «Минимаркет» (ЛР №2, вариант Б).\n";
    AppState state;
    seedDemoData(state);
    mainMenu(state);
    return 0;
}

// main.cpp — демонстрационная программа-симуляция «Минимаркет» (вариант Б: меню-симуляция).
// Файл содержит весь интерактивный интерфейс: структуру AppState («мир» магазина),
// утилиты ввода-вывода, выбор объектов, обёртку safe для обработки исключений,
// заполнение демо-данными seedDemoData и иерархию меню.
// Иерархия меню: главное меню -> роли сотрудников (кассир, кладовщик, менеджер,
// директор, поставщик), меню покупателя, справочники, отчёты и аналитика,
// а также ручная демонстрация всех 15 пользовательских исключений.
// Каждое действие выполняется внутри safe(), поэтому доменные исключения
// не завершают симуляцию, а выводятся пользователю с пояснением.
// Ввод защищён функциями readInt/readDouble/readString/readMenuChoice.
