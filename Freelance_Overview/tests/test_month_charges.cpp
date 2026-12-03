#include <gtest/gtest.h>
#include "billing_calc.h"
#include "default_rates.h"

using namespace BillingCalc;

using namespace DefaultRates;

// 8 000 € earned in a month without VAT: what goes to URSSAF and taxes, and what is left.
TEST(MonthCharges, MonthWithoutVat)
{
    const MonthCharges charges = monthCharges(8000, URSSAF, INCOME_TAX, COSTS, false);

    EXPECT_NEAR(charges.urssaf, 1704, 0.01);
    EXPECT_NEAR(charges.tva, 0, 0.01);
    EXPECT_NEAR(charges.taxes, 1560, 0.01);
    EXPECT_NEAR(charges.total, 3314, 0.01);
    EXPECT_NEAR(charges.net, 4686, 0.01);
}

// Same month with VAT enabled: 1 600 € of VAT is collected from the client and paid back,
// so the net income does not change.
TEST(MonthCharges, VatIsCollectedThenPaidBack)
{
    const MonthCharges charges = monthCharges(8000, URSSAF, INCOME_TAX, COSTS, true);

    EXPECT_NEAR(charges.tva, 1600, 0.01);
    EXPECT_NEAR(charges.total, 4914, 0.01);
    EXPECT_NEAR(charges.net, 4686, 0.01);
}

// The Excel overview shows two net incomes for the same 8 000 € month:
// with the "versement libératoire" option and with the standard income tax.
TEST(MonthCharges, NetIncomeWithVersementLiberatoireAndWithStandardTax)
{
    EXPECT_NEAR(netIncome(8000, URSSAF, VERSEMENT_LIBERATOIRE, COSTS), 6070, 0.01);
    EXPECT_NEAR(netIncome(8000, URSSAF, INCOME_TAX, COSTS), 4686, 0.01);
}
