#include <gtest/gtest.h>
#include "billing_calc.h"

using namespace BillingCalc;

// Invoice of 8 400 € excluding VAT: 1 680 € of VAT, 10 080 € including VAT.
TEST(InvoiceVat, AmountsPrintedOnTheInvoice)
{
    const VatAmounts amounts = vatOn(8400);

    EXPECT_NEAR(amounts.vat, 1680, 0.01);
    EXPECT_NEAR(amounts.totalWithVat, 10080, 0.01);
}
