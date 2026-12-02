#include "sales/Return.h"
#include "sales/Receipt.h"
#include "sales/ReceiptItem.h"

Return::Return(std::shared_ptr<Receipt> receipt, std::string reason)
    : receipt_(receipt),
      reason_(reason)
{
}

void Return::addItem(std::shared_ptr<ReceiptItem> item) {
    if (item) {
        items_.push_back(item);
    }
}

bool Return::validateReturnWindow() const {
    return receipt_ != nullptr && receipt_->isClosed() && !items_.empty();
}

double Return::getRefundAmount() const {
    double total = 0.0;
    for (const auto& item : items_) {
        if (item) {
            total += item->getSubtotal();
        }
    }
    return total;
}

std::shared_ptr<Receipt> Return::getReceipt() const {
    return receipt_;
}

const std::string& Return::getReason() const {
    return reason_;
}

const std::vector<std::shared_ptr<ReceiptItem>>& Return::getItems() const {
    return items_;
}

// Return — возврат товара по чеку: чек, причина и позиции к возврату.
// validateReturnWindow требует закрытый чек и непустой список позиций; getRefundAmount суммирует их стоимость.
