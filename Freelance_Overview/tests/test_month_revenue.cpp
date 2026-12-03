#include <gtest/gtest.h>
#include "billing_calc.h"

using namespace BillingCalc;

// A full month of work: 20 days at 400 € a day.
TEST(MonthRevenue, FullMonthAtDailyRate)
{
    EXPECT_EQ(monthRevenue(400, 20), 8000u);
}

// A month with a half day off and an odd daily rate: 19.5 days at 425 € = 8 287.50 €,
// saved as 8 288 € (rounded to the euro, not truncated to 8 287 €).
TEST(MonthRevenue, HalfDayWithOddDailyRateIsRoundedToTheEuro)
{
    EXPECT_EQ(monthRevenue(425, 19.5), 8288u);
}
