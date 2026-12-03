#include <gtest/gtest.h>
#include "billing_calc.h"

using namespace BillingCalc;

// A full month of work: 20 days at 400 € a day.
TEST(MonthRevenue, FullMonthAtDailyRate)
{
    EXPECT_EQ(monthRevenue(400, 20), 8000u);
}
