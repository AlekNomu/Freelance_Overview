#include <gtest/gtest.h>
#include "billing_calc.h"

using namespace BillingCalc;

// A half-day mission is the only work of the month: it can be saved.
TEST(ActivityValidation, HalfDayMissionIsAccepted)
{
    EXPECT_TRUE(isValidActivity(2026, 3, 0.5, 400, 2026));
}

// No day selected: nothing to save.
TEST(ActivityValidation, MonthWithoutWorkIsRefused)
{
    EXPECT_FALSE(isValidActivity(2026, 3, 0, 400, 2026));
}
