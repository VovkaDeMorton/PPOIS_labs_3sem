#include "catalog/Barcode.h"

Barcode::Barcode(std::string code, std::string format)
    : code_(code),
      format_(format)
{
}

bool Barcode::isValid() const {
    if (code_.empty()) {
        return false;
    }
    for (char c : code_) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

std::string Barcode::toString() const {
    return format_ + ": " + code_;
}

const std::string& Barcode::getCode() const {
    return code_;
}

void Barcode::setCode(const std::string& code) {
    code_ = code;
}

const std::string& Barcode::getFormat() const {
    return format_;
}

void Barcode::setFormat(const std::string& format) {
    format_ = format;
}

// Barcode — штрихкод товара: код и формат (например, EAN-13).
// isValid проверяет, что код непустой и состоит только из цифр; toString даёт строку "формат: код".
// Штрихкод считается корректным, если код непустой и состоит только из цифр.
