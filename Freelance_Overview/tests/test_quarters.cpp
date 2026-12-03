#include <gtest/gtest.h>
#include "billing_calc.h"
#include "default_rates.h"

using namespace BillingCalc;

namespace
{
enum { JAN = 1, FEB, MAR, APR, MAY, JUN, JUL, AUG, SEP, OCT, NOV, DEC };

// Year of payments, indexed by payment month
struct PaymentYear
{
    std::array<MonthCharges, 12> months{};

    PaymentYear & paid(int month, uint32_t revenue)
    {
        months[month - 1] = monthCharges(revenue, DefaultRates::URSSAF, DefaultRates::INCOME_TAX, DefaultRates::COSTS, false);
        return *this;
    }
};
}

// A full year with 8 000 € paid every month: 24 000 € per quarter.
TEST(Quarters, FullYear)
{
    PaymentYear year;
    for(int month = JAN; month <= DEC; month++)
    {
        year.paid(month, 8000);
    }

    const auto quarters = sumByQuarter(year.months);

    for(const MonthCharges & quarter : quarters)
    {
        EXPECT_NEAR(quarter.revenue, 24000, 0.01);
    }
}

// Activity started in the autumn: first payments in November and December.
// Both belong to the 4th quarter.
TEST(Quarters, ActivityStartedInTheFourthQuarter)
{
    const auto quarters = sumByQuarter(PaymentYear().paid(NOV, 8000).paid(DEC, 8000).months);

    EXPECT_NEAR(quarters[0].revenue, 0, 0.01);
    EXPECT_NEAR(quarters[1].revenue, 0, 0.01);
    EXPECT_NEAR(quarters[2].revenue, 0, 0.01);
    EXPECT_NEAR(quarters[3].revenue, 16000, 0.01);
}

// A payment in February, then a break until November (e.g. parental leave).
TEST(Quarters, LongBreakBetweenTwoPayments)
{
    const auto quarters = sumByQuarter(PaymentYear().paid(FEB, 8000).paid(NOV, 6000).months);

    EXPECT_NEAR(quarters[0].revenue, 8000, 0.01);
    EXPECT_NEAR(quarters[1].revenue, 0, 0.01);
    EXPECT_NEAR(quarters[2].revenue, 0, 0.01);
    EXPECT_NEAR(quarters[3].revenue, 6000, 0.01);
}
