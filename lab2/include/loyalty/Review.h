#pragma once

#include <memory>
#include <string>

class Customer;
class Product;

/**
 * @brief Отзыв покупателя о товаре.
 */
class Review {
public:
    Review(std::shared_ptr<Customer> author, std::shared_ptr<Product> product, int rating);
    ~Review() = default;

    /** @brief Опубликовать отзыв (с проверкой рейтинга). @return true, если отзыв корректен. */
    bool publish();
    /** @brief Краткое текстовое описание отзыва. */
    std::string summarize() const;

    std::shared_ptr<Customer> getAuthor() const;
    std::shared_ptr<Product> getProduct() const;
    int getRating() const;
    void setRating(int rating);
    const std::string& getText() const;
    void setText(const std::string& text);
    bool isPublished() const;

private:
    int rating_;
    std::string text_;
    bool published_;
    std::shared_ptr<Customer> author_;
    std::shared_ptr<Product> product_;
};
