#pragma once

#include <memory>
#include <string>

class Customer;
class Store;

/**
 * @brief Жалоба покупателя на магазин.
 */
class Complaint {
public:
    Complaint(std::shared_ptr<Customer> author, std::shared_ptr<Store> store,
              const std::string& text);
    ~Complaint() = default;

    /** @brief Закрыть жалобу с указанием решения. */
    void resolve(const std::string& resolution);
    /** @brief Обработана ли жалоба. */
    bool isResolved() const;

    std::shared_ptr<Customer> getAuthor() const;
    std::shared_ptr<Store> getStore() const;
    const std::string& getText() const;
    const std::string& getResolution() const;

private:
    std::string text_;
    std::string resolution_;
    bool resolved_;
    std::shared_ptr<Customer> author_;
    std::shared_ptr<Store> store_;
};
