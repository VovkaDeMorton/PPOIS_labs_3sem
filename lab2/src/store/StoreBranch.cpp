#include "store/StoreBranch.h"
#include "store/Store.h"

StoreBranch::StoreBranch(std::string branchName, std::shared_ptr<Address> address,
                         std::shared_ptr<Store> parentStore)
    : branchName_(branchName),
      address_(address),
      parentStore_(parentStore),
      open_(false)
{
}

void StoreBranch::open() {
    open_ = true;
}

void StoreBranch::close() {
    open_ = false;
}

std::string StoreBranch::getFullName() const {
    if (parentStore_) {
        return parentStore_->getName() + " — " + branchName_;
    }
    return branchName_;
}

const std::string& StoreBranch::getBranchName() const {
    return branchName_;
}

std::shared_ptr<Address> StoreBranch::getAddress() const {
    return address_;
}

void StoreBranch::setAddress(std::shared_ptr<Address> address) {
    address_ = address;
}

std::shared_ptr<Store> StoreBranch::getParentStore() const {
    return parentStore_;
}

bool StoreBranch::isOpen() const {
    return open_;
}

// StoreBranch — филиал магазина: название, адрес, родительский магазин и флаг открытия.
// getFullName склеивает имя сети и филиала; open/close переключают флаг open_.
