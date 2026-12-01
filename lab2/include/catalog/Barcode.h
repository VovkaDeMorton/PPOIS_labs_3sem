#pragma once

#include <string>

/**
 * @brief Штрихкод товара.
 */
class Barcode {
public:
    Barcode(std::string code, std::string format);
    ~Barcode() = default;

    /** @brief Проверка корректности штрихкода. */
    bool isValid() const;
    /** @brief Строковое представление штрихкода. */
    std::string toString() const;

    const std::string& getCode() const;
    void setCode(const std::string& code);
    const std::string& getFormat() const;
    void setFormat(const std::string& format);

private:
    std::string code_;
    std::string format_;
};
