#include "loyalty/LoyaltyProgram.h"
#include "loyalty/LoyaltyCard.h"

LoyaltyProgram::LoyaltyProgram(std::string name, double pointsPerRub)
    : name_(name),
      pointsPerRub_(pointsPerRub),
      active_(true)
{
}

void LoyaltyProgram::registerCard(std::shared_ptr<LoyaltyCard> card) {
    if (card) {
        cards_.push_back(card);
    }
}

std::shared_ptr<LoyaltyCard> LoyaltyProgram::findCardByNumber(const std::string& number) const {
    for (const auto& card : cards_) {
        if (card && card->getNumber() == number) {
            return card;
        }
    }
    return nullptr;
}

int LoyaltyProgram::calculatePoints(double amount) const {
    return static_cast<int>(amount * pointsPerRub_);
}

const std::string& LoyaltyProgram::getName() const {
    return name_;
}

double LoyaltyProgram::getPointsPerRub() const {
    return pointsPerRub_;
}

void LoyaltyProgram::setPointsPerRub(double pointsPerRub) {
    pointsPerRub_ = pointsPerRub;
}

bool LoyaltyProgram::isActive() const {
    return active_;
}

void LoyaltyProgram::setActive(bool active) {
    active_ = active;
}

const std::vector<std::shared_ptr<LoyaltyCard>>& LoyaltyProgram::getCards() const {
    return cards_;
}

// LoyaltyProgram — программа лояльности: имя, курс баллов за рубль и список карт.
// registerCard добавляет карту, findCardByNumber ищет по номеру,
// calculatePoints = int(сумма * pointsPerRub).
