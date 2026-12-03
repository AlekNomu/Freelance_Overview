#ifndef BILLING_CALC_H
#define BILLING_CALC_H

/************ Includes ************/
#include <array>
#include <cstdint>
#include <QDate>
#include "common.h"

/**
 * @brief Pure billing calculations (no UI, no database).
 * @details Used by the controllers and drivers, and covered by the unit tests.
 */
namespace BillingCalc
{
/************ Constants ************/
constexpr double VAT_RATE = 0.2;  /**< French standard VAT rate */
constexpr uint16_t MAX_TJM = 2000; /**< Highest daily rate accepted (€) */

/************ Structures ************/
/**
 * @brief Money for one month (or a sum of months): revenue and everything paid from it
 */
struct MonthCharges
{
    double revenue = 0; /**< Revenue (C.A.) */
    double urssaf = 0;  /**< URSSAF contributions */
    double tva = 0;     /**< VAT collected (0 when VAT is not enabled) */
    double taxes = 0;   /**< Income tax */
    double costs = 0;   /**< Costs */
    double total = 0;   /**< Everything paid: urssaf + tva + taxes + costs */
    double net = 0;     /**< What is left: revenue + tva - total */

    /**
     * @brief Add the amounts of another month
     * @param _other : Month to add
     * @return This month, with the amounts added
     */
    MonthCharges & operator+=(const MonthCharges & _other);
};

/**
 * @brief Due date of an invoice and number of months between the work and the payment
 */
struct BillTerm
{
    QDate dueDate;    /**< Date the invoice must be paid */
    uint8_t monthGap; /**< Months between the work and the payment */
};

/**
 * @brief VAT amounts printed on an invoice
 */
struct VatAmounts
{
    double vat;          /**< VAT amount */
    double totalWithVat; /**< Total including VAT */
};

/************ Functions ************/
/**
 * @brief Revenue of a month, rounded to the euro
 * @param _u16Tjm : Daily rate (€)
 * @param _dWorkDays : Days worked (half days allowed)
 * @return Revenue (€)
 */
uint32_t monthRevenue(uint16_t _u16Tjm, double _dWorkDays);

/**
 * @brief Charges of a month, with the rates saved with it
 * @param _u32Revenue : Revenue (€)
 * @param _dUrssafRate : URSSAF rate (0.213 for 21.3 %)
 * @param _dTaxRate : Income tax rate
 * @param _dCosts : Costs (€)
 * @param _bIsTva : True if VAT is charged
 * @return Revenue, charges and net income of the month
 */
MonthCharges monthCharges(uint32_t _u32Revenue, double _dUrssafRate, double _dTaxRate, double _dCosts, bool _bIsTva);

/**
 * @brief Net income: revenue - URSSAF - income tax - costs
 * @param _u32Revenue : Revenue (€)
 * @param _dUrssafRate : URSSAF rate
 * @param _dIncomeTaxRate : Standard income tax rate or "versement libératoire" rate
 * @param _dCosts : Costs (€)
 * @return Net income (€)
 */
double netIncome(uint32_t _u32Revenue, double _dUrssafRate, double _dIncomeTaxRate, double _dCosts);

/**
 * @brief Sum the months of a year into quarters
 * @param _aByPaymentMonth : Charges by payment month, January first
 * @return Charges by quarter, first quarter first
 */
std::array<MonthCharges, NB_QUARTERS_IN_YEAR> sumByQuarter(const std::array<MonthCharges, NB_MONTH_IN_YEAR> & _aByPaymentMonth);

/**
 * @brief Average per month of a yearly total
 * @param _sTotal : Total of the year
 * @param _u8MonthCount : Number of months paid
 * @return Average per month, 0 when no month was paid
 */
MonthCharges averagePerMonth(const MonthCharges & _sTotal, uint8_t _u8MonthCount);

/**
 * @brief Days that can still be worked this year before reaching the revenue cap
 * @param _u32MaxAE : Yearly revenue cap (€)
 * @param _u16Tjm : Daily rate (€)
 * @param _dDaysWorkedInYear : Days already worked this year
 * @return Days left, negative when the cap is exceeded
 */
double remainingDaysBeforeCap(uint32_t _u32MaxAE, uint16_t _u16Tjm, double _dDaysWorkedInYear);

/**
 * @brief Tell if the app must suggest enabling VAT
 * @param _u32CaOtherMonthsThisYear : Revenue already saved this year, without the month being saved (€)
 * @param _u32CaThisMonth : Revenue of the month being saved (€)
 * @param _u32CaPreviousYear : Revenue of the previous year (€)
 * @param _bTvaEnabled : True if VAT is already enabled
 * @return True if a VAT threshold is reached and VAT is not enabled yet
 */
bool shouldSuggestTva(uint32_t _u32CaOtherMonthsThisYear, uint32_t _u32CaThisMonth, uint32_t _u32CaPreviousYear, bool _bTvaEnabled);

/**
 * @brief "End of next month" payment term
 * @param _u16Year : Year of the work
 * @param _u8Month : Month of the work (1 to 12)
 * @return Due date and month gap
 */
BillTerm endOfNextMonthTerm(uint16_t _u16Year, uint8_t _u8Month);

/**
 * @brief Number of months between the work and a chosen due date
 * @param _u8WorkMonth : Month of the work (1 to 12)
 * @param _qDueDate : Due date, at most 3 months after the work
 * @return Month gap
 */
uint8_t monthGap(uint8_t _u8WorkMonth, const QDate & _qDueDate);

/**
 * @brief Tell if a month of activity can be saved
 * @param _u16Year : Year of the work
 * @param _u8Month : Month of the work (1 to 12)
 * @param _dWorkDays : Days worked
 * @param _u16Tjm : Daily rate (€)
 * @param _iCurrentYear : Current year
 * @return True if every value is in its accepted range
 */
bool isValidActivity(uint16_t _u16Year, uint8_t _u8Month, double _dWorkDays, uint16_t _u16Tjm, int _iCurrentYear);

/**
 * @brief VAT amounts of an invoice
 * @param _u32TotalExclVat : Total excluding VAT (€)
 * @return VAT and total including VAT
 */
VatAmounts vatOn(uint32_t _u32TotalExclVat);
}

#endif // BILLING_CALC_H
