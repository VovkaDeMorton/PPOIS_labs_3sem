#include <gtest/gtest.h>

#include <memory>

#include "loyalty/Complaint.h"
#include "loyalty/LoyaltyCard.h"
#include "loyalty/LoyaltyProgram.h"
#include "loyalty/Review.h"
#include "people/Customer.h"
#include "catalog/Product.h"
#include "store/Store.h"

// LoyaltyProgram: регистрация карт, поиск, начисление баллов.
TEST(LoyaltyProgramTest, CardsAndPoints) {
    LoyaltyProgram program("Клуб Минимаркет", 0.05);
    EXPECT_EQ(program.getName(), "Клуб Минимаркет");
    EXPECT_DOUBLE_EQ(program.getPointsPerRub(), 0.05);
    EXPECT_TRUE(program.isActive());
    EXPECT_EQ(program.calculatePoints(100.0), 5);
    auto card = std::make_shared<LoyaltyCard>("LC-0001", nullptr);
    program.registerCard(card);
    program.registerCard(nullptr);
    EXPECT_EQ(program.getCards().size(), 1u);
    EXPECT_EQ(program.findCardByNumber("LC-0001"), card);
    EXPECT_EQ(program.findCardByNumber("LC-9999"), nullptr);
}

TEST(LoyaltyProgramTest, ActiveFlag) {
    LoyaltyProgram program("Клуб", 1.0);
    program.setActive(false);
    EXPECT_FALSE(program.isActive());
    program.setPointsPerRub(2.0);
    EXPECT_DOUBLE_EQ(program.getPointsPerRub(), 2.0);
}

// LoyaltyCard: начисление, списание, уровень.
TEST(LoyaltyCardTest, AccrueAndRedeem) {
    auto program = std::make_shared<LoyaltyProgram>("Клуб", 1.0);
    auto card = std::make_shared<LoyaltyCard>("LC-0001", nullptr);
    card->setProgram(program);
    EXPECT_EQ(card->getNumber(), "LC-0001");
    EXPECT_EQ(card->getPoints(), 0);
    EXPECT_EQ(card->getLevel(), "Bronze");
    card->accruePoints(100.0);
    EXPECT_EQ(card->getPoints(), 100);
    EXPECT_TRUE(card->redeemPoints(40));
    EXPECT_EQ(card->getPoints(), 60);
    EXPECT_FALSE(card->redeemPoints(1000));
    EXPECT_FALSE(card->redeemPoints(0));
}

TEST(LoyaltyCardTest, Levels) {
    auto program = std::make_shared<LoyaltyProgram>("Клуб", 1.0);
    auto card = std::make_shared<LoyaltyCard>("LC-0001", nullptr);
    card->setProgram(program);
    card->accruePoints(500.0);
    EXPECT_EQ(card->getLevel(), "Silver");
    card->accruePoints(1500.0);
    EXPECT_EQ(card->getLevel(), "Gold");
    card->redeemPoints(2000);
    EXPECT_EQ(card->getLevel(), "Bronze");
}

TEST(LoyaltyCardTest, NoProgramNoPoints) {
    auto card = std::make_shared<LoyaltyCard>("LC-0001", nullptr);
    card->accruePoints(100.0);
    EXPECT_EQ(card->getPoints(), 0);
}

// Review: публикация и описание.
TEST(ReviewTest, Publish) {
    auto customer = std::make_shared<Customer>("Сергей", "Соколов", "+79001112233");
    auto product = std::make_shared<Product>("Молоко", nullptr, nullptr);
    Review review(customer, product, 5);
    review.setText("Отличный товар");
    EXPECT_FALSE(review.isPublished());
    EXPECT_TRUE(review.publish());
    EXPECT_TRUE(review.isPublished());
    EXPECT_NE(review.summarize().find("Молоко"), std::string::npos);
    EXPECT_EQ(review.getAuthor(), customer);
    EXPECT_EQ(review.getProduct(), product);
    EXPECT_EQ(review.getRating(), 5);
}

TEST(ReviewTest, InvalidRating) {
    Review review(nullptr, nullptr, 0);
    EXPECT_FALSE(review.publish());
    review.setRating(3);
    EXPECT_EQ(review.getRating(), 3);
    EXPECT_TRUE(review.publish());
}

// Complaint: решение и статус.
TEST(ComplaintTest, Resolve) {
    auto customer = std::make_shared<Customer>("Сергей", "Соколов", "+79001112233");
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    Complaint complaint(customer, store, "Долгая очередь");
    EXPECT_FALSE(complaint.isResolved());
    EXPECT_EQ(complaint.getText(), "Долгая очередь");
    EXPECT_EQ(complaint.getAuthor(), customer);
    EXPECT_EQ(complaint.getStore(), store);
    complaint.resolve("Добавлен кассир");
    EXPECT_TRUE(complaint.isResolved());
    EXPECT_EQ(complaint.getResolution(), "Добавлен кассир");
}
