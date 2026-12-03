#include <gtest/gtest.h>

#include <memory>

#include "sales/BankCard.h"
#include "sales/Basket.h"
#include "sales/CardPayment.h"
#include "sales/CashPayment.h"
#include "sales/CashRegister.h"
#include "sales/OnlineOrder.h"
#include "sales/Order.h"
#include "sales/Payment.h"
#include "sales/PaymentMethod.h"
#include "sales/Receipt.h"
#include "sales/ReceiptItem.h"
#include "sales/Return.h"
#include "sales/Transaction.h"
#include "catalog/Product.h"
#include "catalog/Barcode.h"
#include "catalog/Price.h"
#include "catalog/ProductCategory.h"
#include "people/Customer.h"
#include "people/Cashier.h"
#include "store/Address.h"
#include "store/Store.h"
#include "exceptions/InvalidCardException.h"
#include "exceptions/InsufficientPaymentException.h"
#include "exceptions/InvalidDiscountException.h"

// BankCard: валидность и маскирование номера.
TEST(BankCardTest, ValidAndMasked) {
    auto holder = std::make_shared<Customer>("Сергей", "Соколов", "+79001112233");
    BankCard card("4111111111111111", holder, "12/29");
    EXPECT_TRUE(card.isValid());
    EXPECT_EQ(card.getMaskedNumber(), "************1111");
    EXPECT_EQ(card.getHolder(), holder);
    EXPECT_EQ(card.getExpiryDate(), "12/29");
}

TEST(BankCardTest, Invalid) {
    BankCard empty("", nullptr, "12/29");
    EXPECT_FALSE(empty.isValid());
    BankCard letters("4111ABCD", nullptr, "12/29");
    EXPECT_FALSE(letters.isValid());
    BankCard noExpiry("4111111111111111", nullptr, "");
    EXPECT_FALSE(noExpiry.isValid());
    BankCard shortNumber("1111", nullptr, "12/29");
    EXPECT_EQ(shortNumber.getMaskedNumber(), "1111");
}

// Basket: добавление позиций, итог, очистка.
TEST(BasketTest, ItemsAndTotal) {
    auto customer = std::make_shared<Customer>("Сергей", "Соколов", "+79001112233");
    Basket basket(customer);
    EXPECT_EQ(basket.getCustomer(), customer);
    EXPECT_TRUE(basket.getItems().empty());
    EXPECT_DOUBLE_EQ(basket.getTotal(), 0.0);
    basket.addItem(std::make_shared<ReceiptItem>(nullptr, 2, 50.0));
    basket.addItem(nullptr);
    EXPECT_EQ(basket.getItems().size(), 1u);
    EXPECT_DOUBLE_EQ(basket.getTotal(), 100.0);
    basket.clear();
    EXPECT_TRUE(basket.getItems().empty());
    EXPECT_DOUBLE_EQ(basket.getTotal(), 0.0);
}

// ReceiptItem: подытог, скидка, описание.
TEST(ReceiptItemTest, SubtotalAndDiscount) {
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    ReceiptItem item(product, 3, 100.0);
    EXPECT_DOUBLE_EQ(item.getSubtotal(), 300.0);
    EXPECT_EQ(item.getProduct(), product);
    EXPECT_NE(item.describe().find("Молоко"), std::string::npos);
    item.applyDiscount(10.0);
    EXPECT_DOUBLE_EQ(item.getUnitPrice(), 90.0);
    EXPECT_DOUBLE_EQ(item.getSubtotal(), 270.0);
}

TEST(ReceiptItemTest, InvalidDiscount) {
    ReceiptItem item(nullptr, 1, 100.0);
    EXPECT_THROW(item.applyDiscount(150.0), InvalidDiscountException);
    EXPECT_THROW(item.applyDiscount(-1.0), InvalidDiscountException);
    item.setQuantity(5);
    EXPECT_EQ(item.getQuantity(), 5);
    item.setUnitPrice(20.0);
    EXPECT_DOUBLE_EQ(item.getUnitPrice(), 20.0);
}

// Receipt: позиции, итог, закрытие.
TEST(ReceiptTest, ItemsAndClose) {
    Receipt receipt(nullptr, nullptr);
    EXPECT_FALSE(receipt.isClosed());
    EXPECT_DOUBLE_EQ(receipt.calculateTotal(), 0.0);
    receipt.addItem(std::make_shared<ReceiptItem>(nullptr, 2, 30.0));
    receipt.addItem(nullptr);
    EXPECT_EQ(receipt.getItems().size(), 1u);
    EXPECT_DOUBLE_EQ(receipt.calculateTotal(), 60.0);
    receipt.close();
    EXPECT_TRUE(receipt.isClosed());
}

// PaymentMethod: авторизация и описание.
TEST(PaymentMethodTest, BasicFields) {
    PaymentMethod method("Банковская карта", true);
    EXPECT_EQ(method.getName(), "Банковская карта");
    EXPECT_TRUE(method.requiresAuthorization());
    EXPECT_TRUE(method.authorize());
    EXPECT_EQ(method.describe(), "Банковская карта");
}

// Payment: базовая обработка.
TEST(PaymentTest, ProcessWithMethod) {
    auto method = std::make_shared<PaymentMethod>("Карта", true);
    Payment payment(100.0, nullptr, method);
    EXPECT_DOUBLE_EQ(payment.getAmount(), 100.0);
    EXPECT_EQ(payment.getMethod(), method);
    EXPECT_FALSE(payment.isSuccessful());
    EXPECT_TRUE(payment.process());
    EXPECT_TRUE(payment.isSuccessful());
}

TEST(PaymentTest, ProcessWithoutMethod) {
    Payment payment(100.0, nullptr, nullptr);
    EXPECT_TRUE(payment.process());
    EXPECT_TRUE(payment.isSuccessful());
}

// CashPayment: расчёт сдачи и нехватка средств.
TEST(CashPaymentTest, EnoughCash) {
    CashPayment payment(100.0, nullptr, 150.0);
    EXPECT_TRUE(payment.isEnough());
    EXPECT_TRUE(payment.process());
    EXPECT_TRUE(payment.isSuccessful());
    EXPECT_DOUBLE_EQ(payment.calculateChange(), 50.0);
    EXPECT_DOUBLE_EQ(payment.getCashGiven(), 150.0);
}

TEST(CashPaymentTest, InsufficientThrows) {
    CashPayment payment(100.0, nullptr, 50.0);
    EXPECT_FALSE(payment.isEnough());
    EXPECT_THROW(payment.process(), InsufficientPaymentException);
    EXPECT_FALSE(payment.isSuccessful());
}

// CardPayment: оплата картой и неверная карта.
TEST(CardPaymentTest, ValidCard) {
    auto card = std::make_shared<BankCard>("4111111111111111", nullptr, "12/29");
    CardPayment payment(100.0, nullptr, card);
    EXPECT_TRUE(payment.process());
    EXPECT_TRUE(payment.isSuccessful());
    EXPECT_EQ(payment.getMaskedNumber(), "************1111");
    EXPECT_EQ(payment.getCard(), card);
}

TEST(CardPaymentTest, NullCard) {
    CardPayment payment(100.0, nullptr, nullptr);
    EXPECT_FALSE(payment.process());
    EXPECT_FALSE(payment.isSuccessful());
}

TEST(CardPaymentTest, InvalidCardThrows) {
    auto card = std::make_shared<BankCard>("", nullptr, "12/29");
    CardPayment payment(100.0, nullptr, card);
    EXPECT_THROW(payment.process(), InvalidCardException);
}

// CashRegister: открытие/закрытие, кассир.
TEST(CashRegisterTest, OpenClose) {
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    CashRegister cashRegister("KASSA-1", store);
    EXPECT_EQ(cashRegister.getId(), "KASSA-1");
    EXPECT_EQ(cashRegister.getStore(), store);
    EXPECT_FALSE(cashRegister.isOpen());
    cashRegister.open();
    EXPECT_TRUE(cashRegister.isOpen());
    cashRegister.close();
    EXPECT_FALSE(cashRegister.isOpen());
    EXPECT_DOUBLE_EQ(cashRegister.getBalance(), 0.0);
    auto cashier = std::make_shared<Cashier>("Анна", "Иванова", "E001");
    cashRegister.setCashier(cashier);
    EXPECT_EQ(cashRegister.getCashier(), cashier);
}

// Transaction: фиксация и откат.
TEST(TransactionTest, CommitRollback) {
    auto cashRegister = std::make_shared<CashRegister>("KASSA-1", nullptr);
    Transaction transaction(nullptr, cashRegister, "2026-11-20");
    EXPECT_FALSE(transaction.isCommitted());
    transaction.commit();
    EXPECT_TRUE(transaction.isCommitted());
    transaction.rollback();
    EXPECT_FALSE(transaction.isCommitted());
    EXPECT_EQ(transaction.getRegister(), cashRegister);
    EXPECT_EQ(transaction.getTimestamp(), "2026-11-20");
}

// Return: окно возврата и сумма возврата.
TEST(ReturnTest, Refund) {
    auto receipt = std::make_shared<Receipt>(nullptr, nullptr);
    receipt->addItem(std::make_shared<ReceiptItem>(nullptr, 2, 50.0));
    Return refund(receipt, "Брак");
    EXPECT_FALSE(refund.validateReturnWindow());
    refund.addItem(std::make_shared<ReceiptItem>(nullptr, 2, 50.0));
    receipt->close();
    EXPECT_TRUE(refund.validateReturnWindow());
    EXPECT_DOUBLE_EQ(refund.getRefundAmount(), 100.0);
    EXPECT_EQ(refund.getReason(), "Брак");
    EXPECT_EQ(refund.getReceipt(), receipt);
}

// Order: статусы.
TEST(OrderTest, PlaceAndCancel) {
    Order order(nullptr, nullptr);
    EXPECT_FALSE(order.getStatus().empty());
    order.place();
    EXPECT_FALSE(order.getStatus().empty());
    order.cancel();
    EXPECT_FALSE(order.getStatus().empty());
}

// OnlineOrder: отслеживание и адрес доставки.
TEST(OnlineOrderTest, Track) {
    auto customer = std::make_shared<Customer>("Сергей", "Соколов", "+79001112233");
    auto basket = std::make_shared<Basket>(customer);
    auto address = std::make_shared<Address>("Москва", "Тверская", "5");
    auto order = std::make_shared<OnlineOrder>(customer, basket, address);
    EXPECT_EQ(order->getDeliveryAddress(), address);
    EXPECT_NE(order->track().find("TRK-"), std::string::npos);
    order->place();
    auto method = std::make_shared<PaymentMethod>("Онлайн", true);
    order->setPaymentMethod(method);
    EXPECT_EQ(order->getPaymentMethod(), method);
}
