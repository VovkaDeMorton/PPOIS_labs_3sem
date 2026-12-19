#include "loyalty/Review.h"
#include "catalog/Product.h"

Review::Review(std::shared_ptr<Customer> author, std::shared_ptr<Product> product, int rating)
    : rating_(rating),
      published_(false),
      author_(author),
      product_(product)
{
}

bool Review::publish() {
    if (rating_ < 1 || rating_ > 5) {
        return false;
    }
    published_ = true;
    return true;
}

std::string Review::summarize() const {
    std::string productName = product_ ? product_->getName() : "товар";
    return productName + ": оценка " + std::to_string(rating_) + " — " + text_;
}

std::shared_ptr<Customer> Review::getAuthor() const {
    return author_;
}

std::shared_ptr<Product> Review::getProduct() const {
    return product_;
}

int Review::getRating() const {
    return rating_;
}

void Review::setRating(int rating) {
    rating_ = rating;
}

const std::string& Review::getText() const {
    return text_;
}

void Review::setText(const std::string& text) {
    text_ = text;
}

bool Review::isPublished() const {
    return published_;
}

// Review — отзыв покупателя: автор, товар, оценка (1..5), текст и флаг публикации.
// publish публикует только при корректной оценке; summarize даёт краткую строку.
