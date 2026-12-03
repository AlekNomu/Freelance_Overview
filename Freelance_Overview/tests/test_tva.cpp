#include <gtest/gtest.h>
#include "billing_calc.h"

using namespace BillingCalc;

// 36 000 € already earned this year, 6 000 € this month: 42 000 € goes over the 41 250 €
// VAT threshold, the app suggests enabling VAT.
TEST(VatSuggestion, ThisMonthGoesOverTheThreshold)
{
    EXPECT_TRUE(shouldSuggestTva(36000, 6000, 0, false));
}

// 40 000 € this year stays under the 41 250 € threshold: no suggestion.
TEST(VatSuggestion, UnderTheThreshold)
{
    EXPECT_FALSE(shouldSuggestTva(34000, 6000, 0, false));
}

// 38 000 € earned last year is over the 37 500 € base threshold: VAT is due this year,
// even with a small revenue so far.
TEST(VatSuggestion, PreviousYearOverTheBaseThreshold)
{
    EXPECT_TRUE(shouldSuggestTva(0, 8000, 38000, false));
}

// VAT is already enabled: the app does not ask again.
TEST(VatSuggestion, VatAlreadyEnabled)
{
    EXPECT_FALSE(shouldSuggestTva(45000, 8000, 50000, true));
}
