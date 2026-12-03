#include <gtest/gtest.h>
#include <QSqlQuery>
#include <QStandardPaths>
#include "driver_sql.h"
#include "default_rates.h"

namespace
{
// A saved month, as the app saves it with the "end of next month" payment term
sBillData month(uint16_t year, uint8_t monthNumber, double workDays, uint16_t tjm = 400)
{
    sBillData bill{};
    bill.u16Year = year;
    bill.u8Month = monthNumber;
    bill.dWorkDays = workDays;
    bill.u16TJM = tjm;
    bill.u32TotalMonth = static_cast<uint32_t>(tjm * workDays);
    bill.dUrsaff = DefaultRates::URSSAF;
    bill.dVl = DefaultRates::VERSEMENT_LIBERATOIRE;
    bill.dTaxeRate = DefaultRates::INCOME_TAX;
    bill.dCosts = DefaultRates::COSTS;
    bill.u32MaxAE = DefaultRates::CAP_2026_SERVICES;
    bill.u8MonthGap = 1;
    bill.sBillTerm = "end of next month";
    bill.bIsTVA = false;
    return bill;
}
}

class BillingDatabase : public ::testing::Test
{
protected:
    static Driver_SQL * database;

    void SetUp() override
    {
        // Safety net: main() enables Qt's test mode, so the database lives in a "qttest" folder.
        // Never run these tests against the real database.
        const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
        ASSERT_TRUE(dataDir.contains("qttest")) << "Refusing to use " << dataDir.toStdString();

        if(database == nullptr)
        {
            database = new Driver_SQL();
            database->init();
        }

        QSqlQuery query;
        ASSERT_TRUE(query.exec("DELETE FROM Billing"));
    }
};

Driver_SQL * BillingDatabase::database = nullptr;

// December 2026 is paid end of January 2027: it counts in 2027's revenue, not 2026's.
TEST_F(BillingDatabase, DecemberInvoiceCountsInTheYearItIsPaid)
{
    database->addBill(month(2026, 11, 20)); // paid in December 2026
    database->addBill(month(2026, 12, 15)); // paid in January 2027

    EXPECT_EQ(Driver_SQL::getTotalMonthByYearAndGap(2026), 8000u);
    EXPECT_EQ(Driver_SQL::getTotalMonthByYearAndGap(2027), 6000u);
}

// January 2027's payments include the work of December 2026.
TEST_F(BillingDatabase, JanuaryPaymentsIncludeDecemberWork)
{
    database->addBill(month(2026, 12, 15));

    QList<sBillData> paidInJanuary;
    ASSERT_TRUE(Driver_SQL::getBillsFromGivenDateAndGap(2027, 1, paidInJanuary));
    ASSERT_EQ(paidInJanuary.size(), 1);
    EXPECT_EQ(paidInJanuary.first().u16Year, 2026);
    EXPECT_EQ(paidInJanuary.first().u8Month, 12);
}

// November is saved, then saved again with a correction: it replaces the first entry
// and is counted once in the yearly revenue.
TEST_F(BillingDatabase, SavingAMonthAgainReplacesIt)
{
    database->addBill(month(2026, 10, 20));
    database->addBill(month(2026, 11, 20));
    database->addBill(month(2026, 11, 22.5));

    EXPECT_EQ(database->getTotalCAForYear(2026), 8000u + 9000u);
    EXPECT_DOUBLE_EQ(Driver_SQL::getBillFromGivenDate(2026, 11).dWorkDays, 22.5);
}

// When November is saved again, the VAT check must only count the other months of the year.
TEST_F(BillingDatabase, YearlyRevenueWithoutTheMonthBeingSavedAgain)
{
    database->addBill(month(2026, 10, 20));
    database->addBill(month(2026, 11, 20));

    EXPECT_EQ(database->getTotalCAForYearExceptMonth(2026, 11), 8000u);
}

// Half days are kept in the number of days worked in the year: 20 + 19.5 = 39.5.
TEST_F(BillingDatabase, HalfDaysAreKeptInTheYearlyTotal)
{
    database->addBill(month(2026, 10, 20));   // paid in November 2026
    database->addBill(month(2026, 11, 19.5)); // paid in December 2026

    EXPECT_DOUBLE_EQ(Driver_SQL::getTotalDaysByYearAndGap(2026), 39.5);
}
