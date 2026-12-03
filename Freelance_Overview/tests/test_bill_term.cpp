#include <gtest/gtest.h>
#include "billing_calc.h"

using namespace BillingCalc;

// Work done in December 2026, invoice due "end of next month": 31/01/2027, paid one month later.
TEST(BillTerm, EndOfNextMonthAcrossTheNewYear)
{
    const BillTerm term = endOfNextMonthTerm(2026, 12);

    EXPECT_EQ(term.dueDate, QDate(2027, 1, 31));
    EXPECT_EQ(term.monthGap, 1);
}

// Work done in January 2028 (leap year): due on 29/02/2028.
TEST(BillTerm, EndOfNextMonthInALeapYear)
{
    EXPECT_EQ(endOfNextMonthTerm(2028, 1).dueDate, QDate(2028, 2, 29));
}

// Work done in November, due date chosen by the client on 15 February: paid 3 months later.
TEST(BillTerm, ChosenDueDateInTheNextYear)
{
    EXPECT_EQ(monthGap(11, QDate(2027, 2, 15)), 3);
}
