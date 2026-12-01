#pragma once

#include <memory>

class PaymentMethod;
class Receipt;

/**
 * @brief Платёж (базовый класс для способов оплаты).
 */
class Payment {
public:
    Payment(double amount, std::shared_ptr<Receipt> receipt,
            std::shared_ptr<PaymentMethod> method);
    virtual ~Payment() = default;

    /** @brief Провести платёж. @return true, если оплата прошла. */
    virtual bool process();
    /** @brief Успешен ли платёж. */
    bool isSuccessful() const;

    double getAmount() const;
    std::shared_ptr<Receipt> getReceipt() const;
    std::shared_ptr<PaymentMethod> getMethod() const;
    void setMethod(std::shared_ptr<PaymentMethod> method);

protected:
    double amount_;
    std::shared_ptr<Receipt> receipt_;
    std::shared_ptr<PaymentMethod> method_;
    bool successful_;
};
