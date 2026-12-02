#include "loyalty/Complaint.h"

Complaint::Complaint(std::shared_ptr<Customer> author, std::shared_ptr<Store> store,
                     const std::string& text)
    : text_(text),
      resolved_(false),
      author_(author),
      store_(store)
{
}

void Complaint::resolve(const std::string& resolution) {
    resolution_ = resolution;
    resolved_ = true;
}

bool Complaint::isResolved() const {
    return resolved_;
}

std::shared_ptr<Customer> Complaint::getAuthor() const {
    return author_;
}

std::shared_ptr<Store> Complaint::getStore() const {
    return store_;
}

const std::string& Complaint::getText() const {
    return text_;
}

const std::string& Complaint::getResolution() const {
    return resolution_;
}

// Complaint — жалоба покупателя: автор, магазин, текст и решение.
// resolve закрывает жалобу с указанием решения; isResolved отдаёт статус.
