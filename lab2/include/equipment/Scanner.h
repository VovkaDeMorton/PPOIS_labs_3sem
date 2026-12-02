#pragma once

#include "Equipment.h"

#include <string>

class Barcode;

/**
 * @brief Сканер штрихкодов.
 */
class Scanner : public Equipment {
public:
    Scanner(std::string name, std::string serialNumber);
    ~Scanner() override = default;

    /** @brief Считать штрихкод. @return Считанный код или пустая строка. */
    std::string scan(const Barcode& barcode);
    /** @brief Сбросить счётчик сканирований. */
    void reset();

    int getScanCount() const;
    bool isConnected() const;
    void setConnected(bool connected);

private:
    int scanCount_;
    bool connected_;
};
