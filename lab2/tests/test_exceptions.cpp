#include <gtest/gtest.h>

#include <string>

#include "exceptions/MarketException.h"
#include "exceptions/CustomerNotFoundException.h"
#include "exceptions/EmployeeNotFoundException.h"
#include "exceptions/ExpiredProductException.h"
#include "exceptions/InsufficientPaymentException.h"
#include "exceptions/InvalidBarcodeException.h"
#include "exceptions/InvalidCardException.h"
#include "exceptions/InvalidDiscountException.h"
#include "exceptions/InvalidPriceException.h"
#include "exceptions/InvalidQuantityException.h"
#include "exceptions/OutOfStockException.h"
#include "exceptions/ProductNotFoundException.h"
#include "exceptions/ShiftConflictException.h"
#include "exceptions/SupplierContractExpiredException.h"
#include "exceptions/WarehouseCapacityException.h"

// MarketException — базовое исключение домена, наследник std::exception.
TEST(MarketExceptionTest, BaseClass) {
    MarketException error("Общая ошибка");
    EXPECT_NE(std::string(error.what()).find("Общая ошибка"), std::string::npos);
    EXPECT_THROW({ throw MarketException("x"); }, std::exception);
}

TEST(ExceptionsTest, BarcodeAndProduct) {
    EXPECT_THROW({ throw InvalidBarcodeException("12AB"); }, InvalidBarcodeException);
    EXPECT_THROW({ throw ProductNotFoundException("0000000000000"); }, ProductNotFoundException);
    try {
        throw ProductNotFoundException("4600000000011");
    } catch (const MarketException& error) {
        EXPECT_NE(std::string(error.what()).find("4600000000011"), std::string::npos);
    }
}

TEST(ExceptionsTest, StockAndCapacity) {
    EXPECT_THROW({ throw OutOfStockException("Молоко"); }, OutOfStockException);
    EXPECT_THROW({ throw WarehouseCapacityException(100); }, WarehouseCapacityException);
    try {
        throw OutOfStockException("Кефир");
    } catch (const MarketException& error) {
        EXPECT_NE(std::string(error.what()).find("Кефир"), std::string::npos);
    }
}

TEST(ExceptionsTest, ExpiredAndPayment) {
    EXPECT_THROW({ throw ExpiredProductException("Кефир"); }, ExpiredProductException);
    EXPECT_THROW({ throw InsufficientPaymentException(100.0, 50.0); }, InsufficientPaymentException);
    try {
        throw InsufficientPaymentException(100.0, 50.0);
    } catch (const MarketException& error) {
        EXPECT_NE(std::string(error.what()).find("100"), std::string::npos);
    }
}

TEST(ExceptionsTest, CardAndDiscount) {
    EXPECT_THROW({ throw InvalidCardException("1234"); }, InvalidCardException);
    EXPECT_THROW({ throw InvalidDiscountException(150.0); }, InvalidDiscountException);
    try {
        throw InvalidDiscountException(150.0);
    } catch (const MarketException& error) {
        EXPECT_NE(std::string(error.what()).find("150"), std::string::npos);
    }
}

TEST(ExceptionsTest, PriceAndQuantity) {
    EXPECT_THROW({ throw InvalidPriceException(-1.0); }, InvalidPriceException);
    EXPECT_THROW({ throw InvalidQuantityException(-5); }, InvalidQuantityException);
    try {
        throw InvalidQuantityException(-5);
    } catch (const MarketException& error) {
        EXPECT_NE(std::string(error.what()).find("-5"), std::string::npos);
    }
}

TEST(ExceptionsTest, ShiftAndPeople) {
    EXPECT_THROW({ throw ShiftConflictException("E001"); }, ShiftConflictException);
    EXPECT_THROW({ throw CustomerNotFoundException("C-999"); }, CustomerNotFoundException);
    EXPECT_THROW({ throw EmployeeNotFoundException("E-999"); }, EmployeeNotFoundException);
    try {
        throw CustomerNotFoundException("C-999");
    } catch (const MarketException& error) {
        EXPECT_NE(std::string(error.what()).find("C-999"), std::string::npos);
    }
}

TEST(ExceptionsTest, ContractExpired) {
    EXPECT_THROW({ throw SupplierContractExpiredException("ПоставщикПлюс"); }, SupplierContractExpiredException);
    try {
        throw SupplierContractExpiredException("ПоставщикПлюс");
    } catch (const MarketException& error) {
        EXPECT_NE(std::string(error.what()).find("ПоставщикПлюс"), std::string::npos);
    }
}

TEST(ExceptionsTest, AllAreMarketExceptions) {
    EXPECT_THROW({ throw InvalidBarcodeException("x"); }, MarketException);
    EXPECT_THROW({ throw ProductNotFoundException("x"); }, MarketException);
    EXPECT_THROW({ throw OutOfStockException("x"); }, MarketException);
    EXPECT_THROW({ throw WarehouseCapacityException(1); }, MarketException);
    EXPECT_THROW({ throw ExpiredProductException("x"); }, MarketException);
    EXPECT_THROW({ throw InsufficientPaymentException(1.0, 0.0); }, MarketException);
    EXPECT_THROW({ throw InvalidCardException("x"); }, MarketException);
    EXPECT_THROW({ throw InvalidDiscountException(1.0); }, MarketException);
    EXPECT_THROW({ throw InvalidPriceException(1.0); }, MarketException);
    EXPECT_THROW({ throw InvalidQuantityException(1); }, MarketException);
    EXPECT_THROW({ throw ShiftConflictException("x"); }, MarketException);
    EXPECT_THROW({ throw CustomerNotFoundException("x"); }, MarketException);
    EXPECT_THROW({ throw EmployeeNotFoundException("x"); }, MarketException);
    EXPECT_THROW({ throw SupplierContractExpiredException("x"); }, MarketException);
}
