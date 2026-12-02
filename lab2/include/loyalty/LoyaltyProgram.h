#pragma once

#include <memory>
#include <string>
#include <vector>

class Customer;
class LoyaltyCard;

/**
 * @brief Программа лояльности магазина.
 */
class LoyaltyProgram {
public:
    LoyaltyProgram(std::string name, double pointsPerRub);
    ~LoyaltyProgram() = default;

    /** @brief Зарегистрировать карту в программе. */
    void registerCard(std::shared_ptr<LoyaltyCard> card);
    /** @brief Найти карту по номеру. @return Карта или nullptr. */
    std::shared_ptr<LoyaltyCard> findCardByNumber(const std::string& number) const;
    /** @brief Рассчитать баллы за сумму покупки. */
    int calculatePoints(double amount) const;

    const std::string& getName() const;
    double getPointsPerRub() const;
    void setPointsPerRub(double pointsPerRub);
    bool isActive() const;
    void setActive(bool active);
    const std::vector<std::shared_ptr<LoyaltyCard>>& getCards() const;

private:
    std::string name_;
    double pointsPerRub_;
    bool active_;
    std::vector<std::shared_ptr<LoyaltyCard>> cards_;
};
