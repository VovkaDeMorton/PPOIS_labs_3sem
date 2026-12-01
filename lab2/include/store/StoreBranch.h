#pragma once

#include <memory>
#include <string>

class Address;
class Store;

/**
 * @brief Филиал магазина.
 */
class StoreBranch {
public:
    StoreBranch(std::string branchName, std::shared_ptr<Address> address,
                std::shared_ptr<Store> parentStore);
    ~StoreBranch() = default;

    /** @brief Открыть филиал. */
    void open();
    /** @brief Закрыть филиал. */
    void close();
    /** @brief Полное название филиала. */
    std::string getFullName() const;

    const std::string& getBranchName() const;
    std::shared_ptr<Address> getAddress() const;
    void setAddress(std::shared_ptr<Address> address);
    std::shared_ptr<Store> getParentStore() const;
    bool isOpen() const;

private:
    std::string branchName_;
    std::shared_ptr<Address> address_;
    std::shared_ptr<Store> parentStore_;
    bool open_;
};
