#include <gtest/gtest.h>
#include "billing_calc.h"
#include "default_rates.h"

using namespace BillingCalc;

// At 400 € a day the 2026 cap allows 209 days: after 120 days, 89 days are left.
TEST(RevenueCap, DaysLeftDuringTheYear)
{
    EXPECT_DOUBLE_EQ(remainingDaysBeforeCap(DefaultRates::CAP_2026_SERVICES, 400, 120), 89);
}

// 215 days worked at 400 €: the cap is exceeded by 6 days.
TEST(RevenueCap, CapExceeded)
{
    EXPECT_DOUBLE_EQ(remainingDaysBeforeCap(DefaultRates::CAP_2026_SERVICES, 400, 215), -6);
}

// Half days count: after 120.5 days, 88.5 days are left.
TEST(RevenueCap, HalfDaysCount)
{
    EXPECT_DOUBLE_EQ(remainingDaysBeforeCap(DefaultRates::CAP_2026_SERVICES, 400, 120.5), 88.5);
}
