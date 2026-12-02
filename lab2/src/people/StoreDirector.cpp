#include "people/StoreDirector.h"
#include "finance/SalesReport.h"

StoreDirector::StoreDirector(std::string firstName, std::string lastName, std::string employeeId)
    : Manager(firstName, lastName, employeeId, "Администрация"),
      budget_(0.0)
{
}

void StoreDirector::setBudget(double budget) {
    budget_ = budget;
}

void StoreDirector::reviewSalesReport(std::shared_ptr<SalesReport> report) {
    if (report) {
        reports_.push_back(report);
    }
}

double StoreDirector::getBudget() const {
    return budget_;
}

std::shared_ptr<Store> StoreDirector::getStore() const {
    return store_;
}

void StoreDirector::setStore(std::shared_ptr<Store> store) {
    store_ = store;
}

// StoreDirector : Manager — директор: бюджет магазина и просмотренные отчёты.
// setBudget задаёт бюджет; reviewSalesReport складывает отчёт в список.
