#include <gtest/gtest.h>

#include <memory>

#include "finance/Analytics.h"
#include "finance/Expense.h"
#include "finance/ExpenseTracker.h"
#include "finance/InventoryReport.h"
#include "finance/Payroll.h"
#include "finance/Salary.h"
#include "finance/SalesReport.h"
#include "finance/Shift.h"
#include "finance/WorkSchedule.h"
#include "inventory/Inventory.h"
#include "inventory/InventoryRecord.h"
#include "inventory/StockItem.h"
#include "inventory/Warehouse.h"
#include "sales/Receipt.h"
#include "sales/ReceiptItem.h"
#include "people/Employee.h"
#include "store/Address.h"
#include "store/Store.h"

// Expense: сумма, корректность, описание.
TEST(ExpenseTest, BasicFields) {
    Expense expense("Аренда", 120000.0, "Аренда");
    EXPECT_EQ(expense.getDescription(), "Аренда");
    EXPECT_DOUBLE_EQ(expense.getAmount(), 120000.0);
    EXPECT_EQ(expense.getCategory(), "Аренда");
    EXPECT_TRUE(expense.isValid());
    EXPECT_NE(expense.summarize().find("Аренда"), std::string::npos);
    expense.setAmount(-1.0);
    EXPECT_FALSE(expense.isValid());
    expense.setCategory("Прочее");
    EXPECT_EQ(expense.getCategory(), "Прочее");
}

// ExpenseTracker: учёт и фильтрация расходов.
TEST(ExpenseTrackerTest, TotalAndFilter) {
    ExpenseTracker tracker;
    EXPECT_DOUBLE_EQ(tracker.getTotal(), 0.0);
    tracker.addExpense(std::make_shared<Expense>("Аренда", 100.0, "Аренда"));
    tracker.addExpense(std::make_shared<Expense>("Свет", 50.0, "Коммунальные"));
    tracker.addExpense(nullptr);
    EXPECT_DOUBLE_EQ(tracker.getTotal(), 150.0);
    EXPECT_EQ(tracker.getExpenses().size(), 2u);
    EXPECT_EQ(tracker.filterByCategory("Аренда").size(), 1u);
    EXPECT_EQ(tracker.filterByCategory("Нет").size(), 0u);
}

// Salary: оклад, надбавка, расчёт на руки.
TEST(SalaryTest, CalculateNet) {
    auto employee = std::make_shared<Employee>("Анна", "Иванова", "E001", "Кассир");
    Salary salary(employee, 1000.0);
    EXPECT_DOUBLE_EQ(salary.calculateNet(), 1000.0);
    salary.applyBonus(10.0);
    EXPECT_DOUBLE_EQ(salary.calculateNet(), 1100.0);
    EXPECT_EQ(salary.getEmployee(), employee);
    EXPECT_DOUBLE_EQ(salary.getBaseAmount(), 1000.0);
    salary.setBaseAmount(2000.0);
    EXPECT_DOUBLE_EQ(salary.calculateNet(), 2200.0);
}

// Payroll: расчётная ведомость.
TEST(PayrollTest, Total) {
    Payroll payroll("2026-11");
    EXPECT_EQ(payroll.getPeriod(), "2026-11");
    EXPECT_DOUBLE_EQ(payroll.calculateTotal(), 0.0);
    payroll.addSalary(std::make_shared<Salary>(nullptr, 1000.0));
    payroll.addSalary(std::make_shared<Salary>(nullptr, 500.0));
    payroll.addSalary(nullptr);
    EXPECT_DOUBLE_EQ(payroll.calculateTotal(), 1500.0);
    EXPECT_EQ(payroll.getSalaries().size(), 2u);
}

// SalesReport: выручка и средний чек.
TEST(SalesReportTest, RevenueAndAverage) {
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    SalesReport report(store, "2026-11");
    EXPECT_EQ(report.getPeriod(), "2026-11");
    EXPECT_EQ(report.getStore(), store);
    EXPECT_DOUBLE_EQ(report.calculateRevenue(), 0.0);
    EXPECT_DOUBLE_EQ(report.averageCheck(), 0.0);
    auto receipt = std::make_shared<Receipt>(nullptr, nullptr);
    receipt->addItem(std::make_shared<ReceiptItem>(nullptr, 2, 50.0));
    report.addReceipt(receipt);
    report.addReceipt(nullptr);
    EXPECT_DOUBLE_EQ(report.calculateRevenue(), 100.0);
    EXPECT_DOUBLE_EQ(report.averageCheck(), 100.0);
    EXPECT_EQ(report.getReceipts().size(), 1u);
}

// Shift: длительность и пересечение.
TEST(ShiftTest, DurationAndOverlap) {
    Shift shift(nullptr, "09:00", "17:30");
    EXPECT_DOUBLE_EQ(shift.duration(), 8.5);
    EXPECT_EQ(shift.getStart(), "09:00");
    EXPECT_EQ(shift.getEnd(), "17:30");
    Shift other(nullptr, "17:00", "20:00");
    EXPECT_TRUE(shift.overlapsWith(other));
    Shift noOverlap(nullptr, "18:00", "20:00");
    EXPECT_FALSE(shift.overlapsWith(noOverlap));
}

// WorkSchedule: смены конкретного сотрудника.
TEST(WorkScheduleTest, ShiftsFor) {
    auto employee = std::make_shared<Employee>("Анна", "Иванова", "E001", "Кассир");
    auto other = std::make_shared<Employee>("Пётр", "Смирнов", "E002", "Менеджер");
    WorkSchedule schedule("2026-11-16");
    EXPECT_EQ(schedule.getWeekStart(), "2026-11-16");
    schedule.addShift(std::make_shared<Shift>(employee, "09:00", "17:00"));
    schedule.addShift(std::make_shared<Shift>(other, "10:00", "18:00"));
    schedule.addShift(nullptr);
    EXPECT_EQ(schedule.getShifts().size(), 2u);
    EXPECT_EQ(schedule.shiftsFor(employee).size(), 1u);
    EXPECT_EQ(schedule.shiftsFor(nullptr).size(), 0u);
}

// InventoryReport: формирование, остаток, дефицит.
TEST(InventoryReportTest, GenerateAndShortages) {
    auto warehouse = std::make_shared<Warehouse>(nullptr, 100);
    auto inventory = std::make_shared<Inventory>(warehouse, "2026-11-20");
    auto stockItem = std::make_shared<StockItem>(nullptr, 3, "");
    inventory->addRecord(std::make_shared<InventoryRecord>(stockItem, 3, 3));
    inventory->addRecord(std::make_shared<InventoryRecord>(std::make_shared<StockItem>(nullptr, 20, ""), 20, 20));
    InventoryReport report(warehouse, "2026-11-20");
    report.generate(inventory);
    EXPECT_EQ(report.getDate(), "2026-11-20");
    EXPECT_EQ(report.getWarehouse(), warehouse);
    EXPECT_EQ(report.totalQuantity(), 23);
    EXPECT_EQ(report.findShortages(10).size(), 1u);
}

// Analytics: выручка, оборачиваемость, сводка.
TEST(AnalyticsTest, RevenueTurnoverSummary) {
    auto store = std::make_shared<Store>("Минимаркет", nullptr);
    auto salesReport = std::make_shared<SalesReport>(store, "2026-11");
    auto receipt = std::make_shared<Receipt>(nullptr, nullptr);
    receipt->addItem(std::make_shared<ReceiptItem>(nullptr, 1, 100.0));
    salesReport->addReceipt(receipt);

    auto warehouse = std::make_shared<Warehouse>(nullptr, 100);
    auto inventory = std::make_shared<Inventory>(warehouse, "2026-11-20");
    inventory->addRecord(std::make_shared<InventoryRecord>(std::make_shared<StockItem>(nullptr, 10, ""), 10, 10));
    auto inventoryReport = std::make_shared<InventoryReport>(warehouse, "2026-11-20");
    inventoryReport->generate(inventory);

    Analytics analytics(salesReport, inventoryReport);
    analytics.setPeriod("2026-11");
    EXPECT_EQ(analytics.getPeriod(), "2026-11");
    EXPECT_EQ(analytics.getSalesReport(), salesReport);
    EXPECT_EQ(analytics.getInventoryReport(), inventoryReport);
    EXPECT_DOUBLE_EQ(analytics.revenue(), 100.0);
    EXPECT_DOUBLE_EQ(analytics.turnover(), 10.0);
    EXPECT_FALSE(analytics.summarize().empty());
}

TEST(AnalyticsTest, NoReports) {
    Analytics analytics(nullptr, nullptr);
    EXPECT_DOUBLE_EQ(analytics.revenue(), 0.0);
    EXPECT_DOUBLE_EQ(analytics.turnover(), 0.0);
}
