#pragma once

#include <memory>
#include <string>

class Customer;
class LoyaltyProgram;

/**
 * @brief Карта лояльности покупателя.
 */
class LoyaltyCard {
public:
    LoyaltyCard(std::string number, std::shared_ptr<Customer> owner);
    ~LoyaltyCard() = default;

    /** @brief Начислить баллы за сумму покупки. */
    void accruePoints(double amount);
    /** @brief Списать баллы. @return true, если баллов хватило. */
    bool redeemPoints(int points);
    /** @brief Пересчитать уровень карты по накопленным баллам. */
    void updateLevel();

    const std::string& getNumber() const;
    int getPoints() const;
    const std::string& getLevel() const;
    std::shared_ptr<Customer> getOwner() const;
    std::shared_ptr<LoyaltyProgram> getProgram() const;
    void setProgram(std::shared_ptr<LoyaltyProgram> program);

private:
    std::string number_;
    int points_;
    std::string level_;
    std::shared_ptr<Customer> owner_;
    std::shared_ptr<LoyaltyProgram> program_;
};
