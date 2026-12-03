#include <gtest/gtest.h>

#include <memory>

#include "services/License.h"
#include "services/Notification.h"
#include "people/Customer.h"
#include "people/Employee.h"
#include "store/Store.h"

// License: номер, тип, срок действия, продление.
TEST(LicenseTest, BasicFields) {
    License license("LIC-001", "Торговая", "2030-01-01");
    EXPECT_EQ(license.getNumber(), "LIC-001");
    EXPECT_EQ(license.getType(), "Торговая");
    EXPECT_EQ(license.getExpiryDate(), "2030-01-01");
    EXPECT_EQ(license.getStore(), nullptr);
}

TEST(LicenseTest, Validity) {
    License license("LIC-001", "Торговая", "2030-01-01");
    EXPECT_TRUE(license.isValid("2029-01-01"));
    EXPECT_TRUE(license.isValid("2030-01-01"));
    EXPECT_FALSE(license.isValid("2031-01-01"));
    License empty("LIC-002", "Санитарная", "");
    EXPECT_FALSE(empty.isValid("2020-01-01"));
}

TEST(LicenseTest, RenewAndStore) {
    License license("LIC-001", "Торговая", "2030-01-01");
    license.renew("2040-01-01");
    EXPECT_EQ(license.getExpiryDate(), "2040-01-01");
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    license.setStore(store);
    EXPECT_EQ(license.getStore(), store);
}

// Notification: отправка, прочтение, получатель.
TEST(NotificationTest, SendToCustomer) {
    Notification notification("Ваш заказ готов", "Заказ");
    EXPECT_EQ(notification.getMessage(), "Ваш заказ готов");
    EXPECT_EQ(notification.getType(), "Заказ");
    EXPECT_FALSE(notification.isRead());
    EXPECT_FALSE(notification.send());
    auto customer = std::make_shared<Customer>("Сергей", "Соколов", "+79001112233");
    notification.setCustomer(customer);
    EXPECT_EQ(notification.getCustomer(), customer);
    EXPECT_TRUE(notification.send());
    notification.markAsRead();
    EXPECT_TRUE(notification.isRead());
}

TEST(NotificationTest, SendToEmployee) {
    Notification notification("Смена начинается", "Смена");
    auto employee = std::make_shared<Employee>("Анна", "Иванова", "E001", "Кассир");
    notification.setEmployee(employee);
    EXPECT_EQ(notification.getEmployee(), employee);
    EXPECT_TRUE(notification.send());
}

TEST(NotificationTest, EmptyTypeNotSent) {
    Notification notification("Текст", "");
    notification.setCustomer(std::make_shared<Customer>("Сергей", "Соколов", "+79001112233"));
    EXPECT_FALSE(notification.send());
}
