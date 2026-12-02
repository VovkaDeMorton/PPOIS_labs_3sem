#include "loyalty/LoyaltyCard.h"
#include "loyalty/LoyaltyProgram.h"

LoyaltyCard::LoyaltyCard(std::string number, std::shared_ptr<Customer> owner)
    : number_(number),
      points_(0),
      level_("Bronze"),
      owner_(owner)
{
}

void LoyaltyCard::accruePoints(double amount) {
    if (program_) {
        points_ += program_->calculatePoints(amount);
    }
    updateLevel();
}

bool LoyaltyCard::redeemPoints(int points) {
    if (points <= 0 || points_ < points) {
        return false;
    }
    points_ -= points;
    updateLevel();
    return true;
}

void LoyaltyCard::updateLevel() {
    if (points_ >= 2000) {
        level_ = "Gold";
    } else if (points_ >= 500) {
        level_ = "Silver";
    } else {
        level_ = "Bronze";
    }
}

const std::string& LoyaltyCard::getNumber() const {
    return number_;
}

int LoyaltyCard::getPoints() const {
    return points_;
}

const std::string& LoyaltyCard::getLevel() const {
    return level_;
}

std::shared_ptr<Customer> LoyaltyCard::getOwner() const {
    return owner_;
}

std::shared_ptr<LoyaltyProgram> LoyaltyCard::getProgram() const {
    return program_;
}

void LoyaltyCard::setProgram(std::shared_ptr<LoyaltyProgram> program) {
    program_ = program;
}

// LoyaltyCard — карта лояльности: номер, баллы, уровень и владелец.
// accruePoints начисляет баллы через программу, redeemPoints списывает,
// updateLevel пересчитывает уровень по порогам баллов (500 / 2000).
