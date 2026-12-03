#include "billing_calc.h"
#include <cmath>

namespace BillingCalc
{

MonthCharges & MonthCharges::operator+=(const MonthCharges & _other)
{
    revenue += _other.revenue;
    urssaf += _other.urssaf;
    tva += _other.tva;
    taxes += _other.taxes;
    costs += _other.costs;
    total += _other.total;
    net += _other.net;
    return *this;
}

uint32_t monthRevenue(uint16_t _u16Tjm, double _dWorkDays)
{
    return static_cast<uint32_t>(std::lround(_u16Tjm * _dWorkDays));
}

MonthCharges monthCharges(uint32_t _u32Revenue, double _dUrssafRate, double _dTaxRate, double _dCosts, bool _bIsTva)
{
    MonthCharges _sCharges;

    _sCharges.revenue = _u32Revenue;
    _sCharges.urssaf = _u32Revenue * _dUrssafRate;
    // Add TVA only if activated
    _sCharges.tva = _bIsTva ? (_u32Revenue * VAT_RATE) : 0;
    _sCharges.taxes = _u32Revenue * _dTaxRate;
    _sCharges.costs = _dCosts;
    _sCharges.total = _sCharges.urssaf + _sCharges.tva + _sCharges.taxes + _sCharges.costs;
    _sCharges.net = _sCharges.revenue + _sCharges.tva - _sCharges.total;

    return _sCharges;
}

double netIncome(uint32_t _u32Revenue, double _dUrssafRate, double _dIncomeTaxRate, double _dCosts)
{
    return _u32Revenue - (_u32Revenue * (_dUrssafRate + _dIncomeTaxRate)) - _dCosts;
}

std::array<MonthCharges, NB_QUARTERS_IN_YEAR> sumByQuarter(const std::array<MonthCharges, NB_MONTH_IN_YEAR> & _aByPaymentMonth)
{
    std::array<MonthCharges, NB_QUARTERS_IN_YEAR> _aQuarters{};

    for(uint8_t _u8MonthIndex = 0; _u8MonthIndex < NB_MONTH_IN_YEAR; _u8MonthIndex++)
    {
        _aQuarters[_u8MonthIndex / NB_MONTHS_IN_QUARTER] += _aByPaymentMonth[_u8MonthIndex];
    }

    return _aQuarters;
}

MonthCharges averagePerMonth(const MonthCharges & _sTotal, uint8_t _u8MonthCount)
{
    MonthCharges _sMean = _sTotal;

    // Nothing paid during the year (e.g. activity started in December)
    if(_u8MonthCount == 0)
    {
        return MonthCharges();
    }

    _sMean.revenue /= _u8MonthCount;
    _sMean.urssaf /= _u8MonthCount;
    _sMean.tva /= _u8MonthCount;
    _sMean.taxes /= _u8MonthCount;
    _sMean.costs /= _u8MonthCount;
    _sMean.total /= _u8MonthCount;
    _sMean.net /= _u8MonthCount;

    return _sMean;
}

double remainingDaysBeforeCap(uint32_t _u32MaxAE, uint16_t _u16Tjm, double _dDaysWorkedInYear)
{
    if(_u16Tjm == 0)
    {
        return 0;
    }

    // Whole days allowed by the cap, minus the days already worked (negative when exceeded)
    return static_cast<double>(_u32MaxAE / _u16Tjm) - _dDaysWorkedInYear;
}

bool shouldSuggestTva(uint32_t _u32CaOtherMonthsThisYear, uint32_t _u32CaThisMonth, uint32_t _u32CaPreviousYear, bool _bTvaEnabled)
{
    if(_bTvaEnabled)
    {
        return false;
    }

    // The revenue of this year goes over the VAT threshold with this month
    if((_u32CaOtherMonthsThisYear + _u32CaThisMonth) >= CA_MAX_BEFORE_TVA)
    {
        return true;
    }

    // The revenue of last year was over the base threshold: VAT is due this year
    return _u32CaPreviousYear >= CA_MAX_TVA_YEAR_N1;
}

BillTerm endOfNextMonthTerm(uint16_t _u16Year, uint8_t _u8Month)
{
    QDate _qDate(_u16Year, _u8Month, FIRST_DAY_IN_MONTH);

    // Last day of the next month
    _qDate = _qDate.addMonths(1);
    _qDate.setDate(_qDate.year(), _qDate.month(), _qDate.daysInMonth());

    return { _qDate, monthGap(_u8Month, _qDate) };
}

uint8_t monthGap(uint8_t _u8WorkMonth, const QDate & _qDueDate)
{
    // The due date is in the next year
    if(_qDueDate.month() < _u8WorkMonth)
    {
        return (_qDueDate.month() + NB_MONTH_IN_YEAR) - _u8WorkMonth;
    }

    return _qDueDate.month() - _u8WorkMonth;
}

bool isValidActivity(uint16_t _u16Year, uint8_t _u8Month, double _dWorkDays, uint16_t _u16Tjm, int _iCurrentYear)
{
    bool _bResult = true;

    // Check the year
    if(_u16Year <= MIN_YEAR)
    {
        _bResult = false;
    }
    else if(_u16Year > (_iCurrentYear + YEAR_TO_SHOW))
    {
        _bResult = false;
    }

    // Check the month
    if(_u8Month > NB_MONTH_IN_YEAR)
    {
        _bResult = false;
    }

    // Check number of work days
    if(_dWorkDays > MAX_DAYS_IN_MONTH)
    {
        _bResult = false;
    }
    else if(_dWorkDays <= MIN_DAYS_IN_MONTH)
    {
        _bResult = false;
    }

    if(_u16Tjm > MAX_TJM)
    {
        _bResult = false;
    }

    return _bResult;
}

VatAmounts vatOn(uint32_t _u32TotalExclVat)
{
    const double _dVat = _u32TotalExclVat * VAT_RATE;
    return { _dVat, _u32TotalExclVat + _dVat };
}

}
