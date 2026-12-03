#include <gtest/gtest.h>
#include "billing_calc.h"

using namespace BillingCalc;

// No day selected: nothing to save.
TEST(ActivityValidation, MonthWithoutWorkIsRefused)
{
    EXPECT_FALSE(isValidActivity(2026, 3, 0, 400, 2026));
}
