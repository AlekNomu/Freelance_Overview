#include <gtest/gtest.h>
#include <cmath>
#include "billing_calc.h"
#include "default_rates.h"

using namespace BillingCalc;

// Activity started in December, paid end of January: nothing was paid during the first year.
// The yearly average is 0 €, not "nan €".
TEST(YearlyAverage, NoPaymentDuringTheYear)
{
    const MonthCharges mean = averagePerMonth(MonthCharges(), 0);

    EXPECT_FALSE(std::isnan(mean.revenue));
    EXPECT_DOUBLE_EQ(mean.revenue, 0);
    EXPECT_DOUBLE_EQ(mean.net, 0);
}

// Three months paid (8 000 €, 6 000 € and 10 000 €): 8 000 € a month on average.
TEST(YearlyAverage, ThreeMonthsPaid)
{
    MonthCharges total;
    total += monthCharges(8000, DefaultRates::URSSAF, DefaultRates::INCOME_TAX, DefaultRates::COSTS, false);
    total += monthCharges(6000, DefaultRates::URSSAF, DefaultRates::INCOME_TAX, DefaultRates::COSTS, false);
    total += monthCharges(10000, DefaultRates::URSSAF, DefaultRates::INCOME_TAX, DefaultRates::COSTS, false);

    const MonthCharges mean = averagePerMonth(total, 3);

    EXPECT_NEAR(mean.revenue, 8000, 0.01);
    EXPECT_NEAR(mean.costs, DefaultRates::COSTS, 0.01);
}
