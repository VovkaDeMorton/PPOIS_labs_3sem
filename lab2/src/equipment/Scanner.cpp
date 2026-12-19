#include "equipment/Scanner.h"
#include "catalog/Barcode.h"

Scanner::Scanner(std::string name, std::string serialNumber)
    : Equipment(name, serialNumber),
      scanCount_(0),
      connected_(false)
{
}

std::string Scanner::scan(const Barcode& barcode) {
    if (!connected_) {
        return std::string();
    }
    ++scanCount_;
    return barcode.getCode();
}

void Scanner::reset() {
    scanCount_ = 0;
}

int Scanner::getScanCount() const {
    return scanCount_;
}

bool Scanner::isConnected() const {
    return connected_;
}

void Scanner::setConnected(bool connected) {
    connected_ = connected;
}

// Scanner : Equipment — сканер штрихкодов со счётчиком сканирований.
// scan работает только при connected_ и возвращает код штрихкода.
// Сканирование возможно только у подключённого сканера.
