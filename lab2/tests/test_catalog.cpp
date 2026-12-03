#include <gtest/gtest.h>

#include <memory>

#include "catalog/Barcode.h"
#include "catalog/Brand.h"
#include "catalog/Discount.h"
#include "catalog/Price.h"
#include "catalog/Product.h"
#include "catalog/ProductCategory.h"
#include "catalog/Promotion.h"
#include "catalog/PromotionRule.h"
#include "exceptions/InvalidDiscountException.h"
#include "exceptions/InvalidPriceException.h"

// Barcode: код и формат, валидность (только цифры).
TEST(BarcodeTest, ValidAndInvalid) {
    Barcode barcode("4600000000011", "EAN-13");
    EXPECT_TRUE(barcode.isValid());
    EXPECT_EQ(barcode.getCode(), "4600000000011");
    EXPECT_EQ(barcode.getFormat(), "EAN-13");
    EXPECT_EQ(barcode.toString(), "EAN-13: 4600000000011");
}

TEST(BarcodeTest, InvalidCases) {
    Barcode empty("", "EAN-13");
    EXPECT_FALSE(empty.isValid());
    Barcode letters("12AB", "EAN-13");
    EXPECT_FALSE(letters.isValid());
    letters.setCode("12345");
    EXPECT_TRUE(letters.isValid());
    letters.setFormat("CODE-128");
    EXPECT_EQ(letters.getFormat(), "CODE-128");
}

// Brand: название, страна, товары бренда.
TEST(BrandTest, BasicFields) {
    Brand brand("Вкусно", "Россия");
    EXPECT_EQ(brand.getName(), "Вкусно");
    EXPECT_EQ(brand.getCountry(), "Россия");
    EXPECT_EQ(brand.getProductCount(), 0u);
    brand.setCountry("Беларусь");
    EXPECT_EQ(brand.getCountry(), "Беларусь");
}

TEST(BrandTest, AddProducts) {
    Brand brand("Вкусно", "Россия");
    brand.addProduct(std::make_shared<Product>("Хлеб", nullptr, nullptr));
    brand.addProduct(nullptr);
    EXPECT_EQ(brand.getProductCount(), 1u);
    EXPECT_EQ(brand.getProducts().size(), 1u);
}

// Discount: процент, период, активность, применение.
TEST(DiscountTest, ValidRange) {
    Discount discount(20.0, "2026-01-01", "2026-12-31");
    EXPECT_DOUBLE_EQ(discount.getPercent(), 20.0);
    EXPECT_TRUE(discount.isActive());
    EXPECT_DOUBLE_EQ(discount.apply(100.0), 80.0);
    EXPECT_EQ(discount.getValidFrom(), "2026-01-01");
    EXPECT_EQ(discount.getValidTo(), "2026-12-31");
}

TEST(DiscountTest, InvalidPercentThrows) {
    EXPECT_THROW(Discount(150.0, "2026-01-01", "2026-12-31"), InvalidDiscountException);
    EXPECT_THROW(Discount(-5.0, "2026-01-01", "2026-12-31"), InvalidDiscountException);
    Discount discount(10.0, "2026-01-01", "2026-12-31");
    EXPECT_THROW(discount.setPercent(200.0), InvalidDiscountException);
}

TEST(DiscountTest, InactiveWhenZeroOrReversed) {
    Discount zero(0.0, "2026-01-01", "2026-12-31");
    EXPECT_FALSE(zero.isActive());
    Discount reversed(10.0, "2026-12-31", "2026-01-01");
    EXPECT_FALSE(reversed.isActive());
}

// Price: сумма, валюта, скидка, форматирование.
TEST(PriceTest, BasicFields) {
    Price price(100.0, "RUB");
    EXPECT_DOUBLE_EQ(price.getAmount(), 100.0);
    EXPECT_EQ(price.getCurrency(), "RUB");
    EXPECT_DOUBLE_EQ(price.getFinalAmount(), 100.0);
    EXPECT_EQ(price.getDiscount(), nullptr);
}

TEST(PriceTest, NegativeThrows) {
    EXPECT_THROW(Price(-1.0, "RUB"), InvalidPriceException);
    Price price(100.0, "RUB");
    EXPECT_THROW(price.setAmount(-10.0), InvalidPriceException);
}

TEST(PriceTest, ApplyDiscount) {
    Price price(100.0, "RUB");
    auto discount = std::make_shared<Discount>(25.0, "2026-01-01", "2026-12-31");
    price.applyDiscount(discount);
    EXPECT_EQ(price.getDiscount(), discount);
    EXPECT_DOUBLE_EQ(price.getFinalAmount(), 75.0);
    price.setCurrency("USD");
    EXPECT_EQ(price.getCurrency(), "USD");
}

// Product: имя, штрихкод, категория, цена, доступность.
TEST(ProductTest, BasicFields) {
    auto barcode = std::make_shared<Barcode>("4600000000011", "EAN-13");
    auto category = std::make_shared<ProductCategory>("Молочное", "desc");
    Product product("Молоко", barcode, category);
    EXPECT_EQ(product.getName(), "Молоко");
    EXPECT_EQ(product.getBarcode(), barcode);
    EXPECT_EQ(product.getCategory(), category);
    EXPECT_EQ(product.getPrice(), nullptr);
    EXPECT_FALSE(product.isAvailable());
    EXPECT_DOUBLE_EQ(product.getFinalPrice(), 0.0);
}

TEST(ProductTest, AvailabilityAndPrice) {
    auto barcode = std::make_shared<Barcode>("4600000000011", "EAN-13");
    Product product("Молоко", barcode, nullptr);
    product.setPrice(std::make_shared<Price>(90.0, "RUB"));
    EXPECT_TRUE(product.isAvailable());
    EXPECT_DOUBLE_EQ(product.getFinalPrice(), 90.0);
    product.applyDiscount(10.0);
    EXPECT_DOUBLE_EQ(product.getFinalPrice(), 81.0);
}

TEST(ProductTest, Setters) {
    Product product("Молоко", nullptr, nullptr);
    product.setName("Кефир");
    EXPECT_EQ(product.getName(), "Кефир");
    auto barcode = std::make_shared<Barcode>("111", "EAN-8");
    product.setBarcode(barcode);
    EXPECT_EQ(product.getBarcode(), barcode);
    auto category = std::make_shared<ProductCategory>("Молочное", "desc");
    product.setCategory(category);
    EXPECT_EQ(product.getCategory(), category);
}

// ProductCategory: товары, удаление, подсчёт.
TEST(ProductCategoryTest, AddRemoveCount) {
    ProductCategory category("Бакалея", "Сыпучие продукты");
    EXPECT_EQ(category.getName(), "Бакалея");
    EXPECT_EQ(category.getDescription(), "Сыпучие продукты");
    category.setDescription("Основные продукты");
    EXPECT_EQ(category.getDescription(), "Основные продукты");
    auto product = std::make_shared<Product>("Гречка", nullptr, nullptr);
    category.addProduct(product);
    category.addProduct(nullptr);
    EXPECT_EQ(category.countProducts(), 1u);
    category.removeProduct("Гречка");
    EXPECT_EQ(category.countProducts(), 0u);
}

// Promotion: правила и товары-участники.
TEST(PromotionTest, RulesAndProducts) {
    Promotion promotion("Осенняя распродажа");
    EXPECT_EQ(promotion.getTitle(), "Осенняя распродажа");
    promotion.setTitle("Зимняя распродажа");
    EXPECT_EQ(promotion.getTitle(), "Зимняя распродажа");
    auto rule = std::make_shared<PromotionRule>(">=", 1000.0);
    promotion.addRule(rule);
    EXPECT_EQ(promotion.getRules().size(), 1u);
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    promotion.addProduct(product);
    EXPECT_TRUE(promotion.isApplicable(product));
    EXPECT_FALSE(promotion.isApplicable(nullptr));
    auto other = std::make_shared<Product>("Хлеб", nullptr, nullptr);
    EXPECT_FALSE(promotion.isApplicable(other));
}

// PromotionRule: операторы сравнения и описание.
TEST(PromotionRuleTest, Matches) {
    PromotionRule greaterEqual(">=", 100.0);
    EXPECT_TRUE(greaterEqual.matches(100.0));
    EXPECT_FALSE(greaterEqual.matches(99.0));
    PromotionRule greater(">", 100.0);
    EXPECT_FALSE(greater.matches(100.0));
    EXPECT_TRUE(greater.matches(101.0));
    PromotionRule lessEqual("<=", 100.0);
    EXPECT_TRUE(lessEqual.matches(100.0));
    PromotionRule less("<", 100.0);
    EXPECT_TRUE(less.matches(50.0));
    PromotionRule equal("==", 100.0);
    EXPECT_TRUE(equal.matches(100.0));
}

TEST(PromotionRuleTest, DefaultAndDescribe) {
    PromotionRule unknown("??", 50.0);
    EXPECT_TRUE(unknown.matches(50.0));
    EXPECT_FALSE(unknown.matches(49.0));
    EXPECT_NE(unknown.describe().find("50"), std::string::npos);
    unknown.setCondition(">");
    unknown.setValue(10.0);
    EXPECT_EQ(unknown.getCondition(), ">");
    EXPECT_DOUBLE_EQ(unknown.getValue(), 10.0);
}
