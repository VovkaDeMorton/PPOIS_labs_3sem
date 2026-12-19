#pragma once

#include <memory>
#include <string>
#include <vector>

class Receipt;
class ReceiptItem;

/**
 * @brief Возврат товара по чеку.
 */
class Return {
public:
    Return(std::shared_ptr<Receipt> receipt, std::string reason);
    ~Return() = default;

    /** @brief Добавить позицию к возврату. */
    void addItem(std::shared_ptr<ReceiptItem> item);
    /** @brief Проверить, укладывается ли возврат в срок. */
    bool validateReturnWindow() const;
    /** @brief Сумма возврата. */
    double getRefundAmount() const;

    std::shared_ptr<Receipt> getReceipt() const;
    const std::string& getReason() const;
    const std::vector<std::shared_ptr<ReceiptItem>>& getItems() const;

private:
    std::shared_ptr<Receipt> receipt_;
    std::vector<std::shared_ptr<ReceiptItem>> items_;
    std::string reason_;
};
