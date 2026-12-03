#include "driver_excel.h"
#include <QStandardPaths>
#include "text_utils.h"
#include "common.h"
#include <QSettings>
#include <QVariant>
#include "mgt_modeldata.hpp"
#include "billing_calc.h"

/****** Constants *******/
constexpr int OVERVIEW_SHEET = 0;                 /**< Sheet selected when the file is opened */
constexpr uint16_t FIRST_ROW = 1;                 /**< Excel rows start at 1 */
constexpr uint16_t FIRST_COL = 1;                 /**< Excel columns start at 1 */
constexpr uint16_t FIRST_ROW_ARRAY = 2;           /**< Row of the yearly array titles */
constexpr uint16_t OFFSET_ROW_EXCEL_2 = 2;        /**< Rows skipped after a month title or a month block */
constexpr uint16_t OFFSET_ROW_EXCEL_4 = 4;        /**< Rows used by the days table of a month */
constexpr uint16_t OFFSET_ROW_ARRAY_QUARTER = 6;  /**< Rows between the yearly array and the quarter array */
constexpr uint16_t OFFSET_COL_ARRAY = 7;          /**< Column of the yearly and quarter arrays */
constexpr uint16_t MORNING_ROW_OFFSET = 1;        /**< Morning row, under the days row */
constexpr uint16_t AFTERNOON_ROW_OFFSET = 2;      /**< Afternoon row, under the morning row */
constexpr double MINIMUM_DAY_WARNING = 30;        /**< Days left before the cap shown in red */
constexpr double TITLE_FONT_SIZE = 22;

/**
 * @brief Columns of a month in the overview sheet
 */
enum E_OVERVIEW_COL : uint16_t
{
    E_OVERVIEW_COL_DAYS = 0,
    E_OVERVIEW_COL_CA,
    E_OVERVIEW_COL_NET_VL,
    E_OVERVIEW_COL_NET_TAXES,
    E_OVERVIEW_COL_BILL_TERM
};

/**
 * @brief Format an amount in euros
 * @param _dAmount : Amount
 * @return Text such as "1234.5 €"
 */
static QString dataInEuros(double _dAmount)
{
    return QString::number(_dAmount) + " €";
}

using namespace QXlsx;

/**
 * @brief Copy charges into the array layout used by writeInFile
 */
static void chargesToArray(const BillingCalc::MonthCharges & _sCharges, double _dData[E_ARRAY_NB])
{
    _dData[E_ARRAY_EARNED_MONTH] = _sCharges.revenue;
    _dData[E_ARRAY_URSAFF] = _sCharges.urssaf;
    _dData[E_ARRAY_TVA] = _sCharges.tva;
    _dData[E_ARRAY_TAXES] = _sCharges.taxes;
    _dData[E_ARRAY_COST] = _sCharges.costs;
    _dData[E_ARRAY_TOTAL] = _sCharges.total;
    _dData[E_ARRAY_REST] = _sCharges.net;
}

/**
 * @brief Charges of all the bills paid in the same month
 */
static BillingCalc::MonthCharges chargesOfBills(const QList<sBillData> & _qListData)
{
    BillingCalc::MonthCharges _sCharges;

    for (const sBillData & _sUserBillData : _qListData)
    {
        _sCharges += BillingCalc::monthCharges(_sUserBillData.u32TotalMonth, _sUserBillData.dUrsaff,
                                               _sUserBillData.dTaxeRate, _sUserBillData.dCosts, _sUserBillData.bIsTVA);
    }

    return _sCharges;
}

Driver_Excel::Driver_Excel()
{
    sOutputFolderPath = NULL;

    u16Row = FIRST_ROW;
    u16Col = FIRST_COL;
}

Driver_Excel::~Driver_Excel()
{

}

void Driver_Excel::init(Driver_SQL * _poDriverSQL)
{
    poDriverSQL = _poDriverSQL;
}

bool Driver_Excel::convert(void)
{
    bool _bResult = false;
    QSet<uint16_t> _qSetYears;
    QSet<uint8_t> _qSetMonths;

    // Reinit var.
    u16Col = FIRST_COL;
    u16Row = FIRST_ROW;
    memset(&sUserBillData, 0, sizeof(sUserBillData));

    _pExcel = new QXlsx::Document();

    // Get all the years into the database
    _qSetYears = poDriverSQL->getUniqueYears();
    // Sort the years
    QList<uint16_t> _qListYears(_qSetYears.begin(), _qSetYears.end());
    std::sort(_qListYears.begin(), _qListYears.end(), std::greater<uint16_t>());

    // Check if there is no year in database
    if(_qSetYears.isEmpty())
    {
        delete _pExcel;
        return _bResult;
    }

    // Check all years
    for(uint16_t _u16Year : _qListYears)
    {
        // Create the overview sheet for all distincts year
        setOverviewSheet(_u16Year);

        // Write the data in the new sheet
        _pExcel->addSheet(QString::number(_u16Year));
        _pExcel->selectSheet(QString::number(_u16Year));

        _qSetMonths = poDriverSQL->getMonthsForYear(_u16Year);
        // Sort the months
        QList<uint8_t> _qListMonths(_qSetMonths.begin(), _qSetMonths.end());
        std::sort(_qListMonths.begin(), _qListMonths.end(), std::greater<uint8_t>());

        // Check if year it is empty
        if(_qSetMonths.isEmpty())
        {
            delete _pExcel;
            return _bResult;
        }

        // Check all months
        for(uint8_t _u8Month : _qListMonths)
        {
            // Get the data for the current month
            sUserBillData = poDriverSQL->getBillFromGivenDate(_u16Year, _u8Month);

            _pExcel->write(u16Row, u16Col, asMonth[(sUserBillData.u8Month - 1)], formatTitle());
            u16Row += OFFSET_ROW_EXCEL_2;

            writeDaysWorked(sUserBillData.u16Year, sUserBillData.u8Month, sUserBillData.dDaysListMorning, sUserBillData.dDaysListAfternoon);
            writeInFile(KEY_JOURTRAVAILLES, QString::number(sUserBillData.dWorkDays) + " " + TEXT_DAYS);
            writeInFile(KEY_TJM, dataInEuros(sUserBillData.u16TJM));
            writeInFile(TEXT_TOTAL, dataInEuros(sUserBillData.u32TotalMonth));
            writeInFile(TEXT_BILL_TERM, sUserBillData.sBillTerm);

            // After every month set a thick top border to be easier to read
            for (uint8_t _u8Day = 0; _u8Day <= MAX_DAYS_IN_MONTH; _u8Day++)
            {
                _pExcel->write(u16Row + 1, (u16Col + (_u8Day)), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_TOP_THICK));
            }


            u16Row += OFFSET_ROW_EXCEL_2;
            memset(&sUserBillData, 0, sizeof(sUserBillData));
        }

        // At the end, resize all the columns to be easier to read
        _pExcel->autosizeColumnWidth();
        u16Row = FIRST_ROW;
        u16Col = FIRST_COL;
    }

    // Select the OVERVIEW_SHEET for the users
    _pExcel->selectSheet(OVERVIEW_SHEET);

    // Create the path for the output file
    GET_MD_QSTRING(MODELDATA_USER_INFOS, E_MD_ATTR_USER_INFOS_FOLDER_PATH, &sOutputFolderPath);
    QString sFilePath = sOutputFolderPath + "/" + "Freelance_Overview.xlsx";
    _pExcel->saveAs(sFilePath);
    _bResult = true;

    // Delete the pointer at the end
    delete _pExcel;

    return _bResult;
}

void Driver_Excel::writeDaysWorked(uint16_t _u16Year, uint8_t _u8Month, uint64_t _u64DaysWorkedMorning, uint64_t _u64DaysWorkedAfternoon)
{
    // Write the morning and afternoon for the future list
    _pExcel->write((u16Row + MORNING_ROW_OFFSET), u16Col, TEXT_MORNING, formatNormal());
    _pExcel->write((u16Row + AFTERNOON_ROW_OFFSET), u16Col, TEXT_AFTERNOON, formatNormal());

    /******** Write every days worked into schedule *******/
    QDate _qDate(_u16Year, _u8Month, FIRST_DAY_IN_MONTH);
    uint8_t _u8DaysInMonth = _qDate.daysInMonth();

    // For every days in the month
    for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= _u8DaysInMonth; _u8Day++)
    {
        // Get the current day and the day of the week
        QDate currentDate(_u16Year, _u8Month, _u8Day);
        uint8_t _u8DayOfWeek = currentDate.dayOfWeek();

        // Get the day name and uppercase on the first case
        QString _sDayName = QLocale(QLocale::system()).dayName(_u8DayOfWeek, QLocale::ShortFormat);
        QString _sDayWeek = (_sDayName.left(1).toUpper() + _sDayName.mid(1)) + " " + QString::number(_u8Day);
        _pExcel->write(u16Row, (u16Col + _u8Day), _sDayWeek, getCellFormat(E_CELL_FORMAT_ITALIC, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

        // For every day, set the border to thin
        _pExcel->write(u16Row + MORNING_ROW_OFFSET, (u16Col + _u8Day), "", formatNormal());
        _pExcel->write(u16Row + AFTERNOON_ROW_OFFSET, (u16Col + _u8Day), "", formatNormal());

        // Only for the week (not saturday and sunday)
        if(_u8DayOfWeek < WEEK_END_DAY)
        {
            // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
            if((_u64DaysWorkedMorning >> (_u8Day - 1)) & 0x01)
            {
                // If yes, write green into the excel under the corresponding day
                _pExcel->write(u16Row + MORNING_ROW_OFFSET, (u16Col + _u8Day), "", formatGreen());
            }
            else
            {
                // If not, write red into the excel under the corresponding day
                _pExcel->write(u16Row + MORNING_ROW_OFFSET, (u16Col + _u8Day), "", formatGray());
            }

            // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
            if((_u64DaysWorkedAfternoon >> (_u8Day - 1)) & 0x01)
            {
                // If yes, write green into the excel under the corresponding day
                _pExcel->write(u16Row + AFTERNOON_ROW_OFFSET, (u16Col + _u8Day), "", formatGreen());
            }
            else
            {
                // If yes, write red into the excel under the corresponding day
                _pExcel->write(u16Row + AFTERNOON_ROW_OFFSET, (u16Col + _u8Day), "", formatGray());
            }
        }
    }

    // Add 4 rows to not delete the content above
    u16Row += OFFSET_ROW_EXCEL_4;
}

void Driver_Excel::setOverviewSheet(uint16_t _u16Year)
{
    QSet<uint8_t> _qSetMonths;
    QStringList _qslTitles;
    double _dTotalDaysYear = 0;
    double _dRemainingDays = 0;
    uint32_t _dTotalMonthYear = 0;
    double _dNetVl = 0;
    double _dNetNormal = 0;
    uint8_t _u8MonthsNb = 0;

    // Create the excel sheet
    _pExcel->addSheet(TEXT_OVERVIEW + QString::number(_u16Year));
    _pExcel->selectSheet(TEXT_OVERVIEW + QString::number(_u16Year));

    // Set the array for all months and quarters
    _u8MonthsNb = setArrayYear(_u16Year);
    setArrayQuarter(_u16Year, _u8MonthsNb);

    // Merge the cells to print the year
    QXlsx::CellRange range(u16Row, u16Col, u16Row, (u16Col + E_OVERVIEW_COL_BILL_TERM));
    _pExcel->mergeCells(range);
    _pExcel->write(u16Row, u16Col, _u16Year, formatTitle());

    // Increment row 1 time for the next datas
    u16Row++;

    // Write the basic datas for the future array
    _qslTitles = {TEXT_DAYS, TEXT_CA, TEXT_NET_WAGE_VL, TEXT_NET_WAGE, TEXT_BILL_TERM};
    writeInFile(_qslTitles, formatBold());

    _qSetMonths = poDriverSQL->getMonthsForYear(_u16Year);
    // Sort the months
    QList<uint8_t> _qListMonths(_qSetMonths.begin(), _qSetMonths.end());
    std::sort(_qListMonths.begin(), _qListMonths.end(), std::less<uint8_t>());

    // Check if year it is empty
    if(_qSetMonths.isEmpty())
    {
        delete _pExcel;
        return;
    }

    // Check all months
    for(uint8_t _u8Month : _qListMonths)
    {
        // Get the data for the current month
        sUserBillData = poDriverSQL->getBillFromGivenDate(_u16Year, _u8Month);

        _dNetVl = BillingCalc::netIncome(sUserBillData.u32TotalMonth, sUserBillData.dUrsaff, sUserBillData.dVl, sUserBillData.dCosts);
        _dNetNormal = BillingCalc::netIncome(sUserBillData.u32TotalMonth, sUserBillData.dUrsaff, sUserBillData.dTaxeRate, sUserBillData.dCosts);

        // Merge the cells to print the current month
        QXlsx::CellRange range(u16Row, u16Col, u16Row, (u16Col + E_OVERVIEW_COL_BILL_TERM));
        _pExcel->mergeCells(range);
        _pExcel->write(u16Row, u16Col, asMonth[(sUserBillData.u8Month - 1)], formatBold());
        u16Row++;

        _pExcel->write(u16Row, (u16Col + E_OVERVIEW_COL_DAYS), sUserBillData.dWorkDays, formatNormal());
        _pExcel->write(u16Row, (u16Col + E_OVERVIEW_COL_CA), dataInEuros(sUserBillData.u32TotalMonth), formatGreen());
        _pExcel->write(u16Row, (u16Col + E_OVERVIEW_COL_NET_VL), dataInEuros(_dNetVl), formatNormal());
        _pExcel->write(u16Row, (u16Col + E_OVERVIEW_COL_NET_TAXES), dataInEuros(_dNetNormal), formatGray());
        _pExcel->write(u16Row, (u16Col + E_OVERVIEW_COL_BILL_TERM), sUserBillData.sBillTerm, formatNormal());
        u16Row++;
    }

    u16Row++;

    // Set the value with the month gap to be more realistic
    _dTotalDaysYear = Driver_SQL::getTotalDaysByYearAndGap(_u16Year);
    _dTotalMonthYear = Driver_SQL::getTotalMonthByYearAndGap(_u16Year);

    _pExcel->write(u16Row, u16Col, TEXT_DAYS_TOTAL_IN + QString::number(_u16Year), formatBold());
    _pExcel->write(u16Row, (u16Col + 1), _dTotalDaysYear, formatNormal());
    u16Row++;

    // Write the number of days remaining for the year before you exceed
    _pExcel->write(u16Row, u16Col, TEXT_DAYS_BEFORE_OVER, formatBold());
    _dRemainingDays = BillingCalc::remainingDaysBeforeCap(sUserBillData.u32MaxAE, sUserBillData.u16TJM, _dTotalDaysYear);
    // Write it in red if <= MINIMUM_DAY_WARNING
    if(_dRemainingDays <= MINIMUM_DAY_WARNING)
    {
        _pExcel->write(u16Row, (u16Col + 1), _dRemainingDays, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_RED, E_CELL_BORDER_ALL_THIN));
    }
    else
    {
        _pExcel->write(u16Row, (u16Col + 1), _dRemainingDays, formatNormal());
    }

    u16Row++;

    _pExcel->write(u16Row, u16Col, TEXT_TOTAL_CA + QString::number(_u16Year), formatBold());
    _pExcel->write(u16Row, (u16Col + 1), dataInEuros(_dTotalMonthYear), formatNormal());
    u16Row++;

    // At the end, resize all the columns to be easier to read
    _pExcel->autosizeColumnWidth();
    u16Row = FIRST_ROW;
    u16Col = FIRST_COL;
}

uint8_t Driver_Excel::setArrayYear(uint16_t _u16Year)
{
    QList<sBillData> _qListData;
    QStringList _qslTitles;
    double _dData[E_ARRAY_NB] = { 0 };
    BillingCalc::MonthCharges _sMonth;
    BillingCalc::MonthCharges _sTotal;
    uint8_t _u8MonthsNb = 0;

    // To not overwrite data in future moments
    u16Row = FIRST_ROW_ARRAY;
    u16Col = OFFSET_COL_ARRAY;

    // Write the basic datas for the future array
    _qslTitles = {"", TEXT_CA, TEXT_URSAFF, TEXT_TVA, TEXT_TAXES, TEXT_COSTS, KEY_TOTAL, TEXT_NET_WAGE};
    writeInFile(_qslTitles, formatDefault());

    // Check all months
    for(uint8_t _u8Month = 1; _u8Month <= NB_MONTH_IN_YEAR; _u8Month++)
    {
        // Get the data for the current month
        if(!poDriverSQL->getBillsFromGivenDateAndGap(_u16Year, _u8Month, _qListData))
        {
            _qListData.clear();
            continue;
        }

        // Write the data of all the bills paid this month into excel
        _sMonth = chargesOfBills(_qListData);
        chargesToArray(_sMonth, _dData);
        writeInFile(asMonth[(_u8Month - 1)], _dData, formatNormal());

        // Store the data for the total
        _sTotal += _sMonth;
        _u8MonthsNb++;

        // Reset values for the next occurences
        _qListData.clear();
    }

    // Write the total and mean data at the end of the table
    chargesToArray(_sTotal, _dData);
    writeInFile(TEXT_TOTAL, _dData, formatBold());

    chargesToArray(BillingCalc::averagePerMonth(_sTotal, _u8MonthsNb), _dData);
    writeInFile(TEXT_MEAN, _dData, formatNormal());

    // Reset for next uses
    u16Row = FIRST_ROW;
    u16Col = FIRST_COL;

    return _u8MonthsNb;
}

void Driver_Excel::setArrayQuarter(uint16_t _u16Year, uint8_t _u8MonthsNb)
{
    QList<sBillData> _qListData;
    QStringList _qslTitles;
    double _dData[E_ARRAY_NB] = { 0 };
    std::array<BillingCalc::MonthCharges, NB_MONTH_IN_YEAR> _aByMonth{};
    BillingCalc::MonthCharges _sTotal;

    // To not overwrite data in future moments
    u16Row = _u8MonthsNb + OFFSET_ROW_ARRAY_QUARTER;
    u16Col = OFFSET_COL_ARRAY;

    // Write the basic datas for the future array
    _qslTitles = {"", TEXT_CA, TEXT_URSAFF, TEXT_TVA, TEXT_TAXES, TEXT_COSTS, KEY_TOTAL, TEXT_NET_WAGE};
    writeInFile(_qslTitles, formatDefault());

    // Check all months
    for(uint8_t _u8Month = 1; _u8Month <= NB_MONTH_IN_YEAR; _u8Month++)
    {
        // Get the data for the current month
        if(poDriverSQL->getBillsFromGivenDateAndGap(_u16Year, _u8Month, _qListData))
        {
            _aByMonth[_u8Month - 1] = chargesOfBills(_qListData);
            _sTotal += _aByMonth[_u8Month - 1];
        }

        // Reset values for the next occurences
        _qListData.clear();
    }

    // Write every quarter, then the total
    const std::array<BillingCalc::MonthCharges, NB_QUARTERS_IN_YEAR> _aQuarters = BillingCalc::sumByQuarter(_aByMonth);

    for(uint8_t _u8Quarter = 0; _u8Quarter < _aQuarters.size(); _u8Quarter++)
    {
        chargesToArray(_aQuarters[_u8Quarter], _dData);
        writeInFile(TEXT_QUARTER + QString::number(_u8Quarter + 1), _dData, formatNormal());
    }

    chargesToArray(_sTotal, _dData);
    writeInFile(TEXT_TOTAL, _dData, formatBold());

    // Reset for next uses
    u16Row = FIRST_ROW;
    u16Col = FIRST_COL;
}

void Driver_Excel::writeInFile(QString _sData, QVariant _pvData)
{
    _pExcel->write(u16Row, u16Col, _sData, formatBold());
    _pExcel->write(u16Row, (u16Col + 1), _pvData, formatBold());

    // Increment the row for the next call
    u16Row++;
}

void Driver_Excel::writeInFile(const QStringList& _qslData, QXlsx::Format _fFirstFormat)
{
    // Write the first data with the specified style
    if (!_qslData.isEmpty())
    {
        _pExcel->write(u16Row, u16Col, _qslData.first(), _fFirstFormat);
    }

    // Write the remaining data
    for (uint8_t _u8I = 1; _u8I < _qslData.size(); _u8I++)
    {
        _pExcel->write(u16Row, (u16Col + _u8I), _qslData[_u8I], formatBold());
    }

    // Increment the row for the next call
    u16Row++;
}

void Driver_Excel::writeInFile(QString _sData, double _dData[E_ARRAY_NB], QXlsx::Format _fDataFormat)
{
    _pExcel->write(u16Row, u16Col, _sData, formatBold());

    for(uint8_t _u8I = 0; _u8I < E_ARRAY_NB; _u8I++)
    {
        _pExcel->write(u16Row, (u16Col + _u8I + 1), dataInEuros(_dData[_u8I]), _fDataFormat);
    }

    // Increment the row for the next call
    u16Row++;
}

QXlsx::Format Driver_Excel::formatDefault(void)
{
    return getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_DEFAULT);
}

QXlsx::Format Driver_Excel::formatBold(void)
{
    return getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN);
}

QXlsx::Format Driver_Excel::formatNormal(void)
{
    return getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN);
}

QXlsx::Format Driver_Excel::formatGreen(void)
{
    return getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GREEN, E_CELL_BORDER_ALL_THIN);
}

QXlsx::Format Driver_Excel::formatGray(void)
{
    return getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GRAY, E_CELL_BORDER_ALL_THIN);
}

QXlsx::Format Driver_Excel::formatTitle(void)
{
    return getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_DEFAULT, E_CELL_FONT_SIZE_BIG);
}

QXlsx::Format Driver_Excel::getCellFormat(uint8_t _u8CellFormat, uint8_t _u8CellColor, uint8_t _u8CellBorder, uint8_t _u8CellFontSize)
{
    QXlsx::Format cellFormat;
    QColor color;

    // For all formats set the alignments to center
    cellFormat.setHorizontalAlignment(Format::AlignHCenter);
    cellFormat.setVerticalAlignment(Format::AlignVCenter);

    switch(_u8CellFormat)
    {
    case E_CELL_FORMAT_BOLD:
        cellFormat.setFontBold(true);
        break;
    case E_CELL_FORMAT_ITALIC:
        cellFormat.setFontItalic(true);
        break;
    case E_CELL_FORMAT_DEFAULT:
    default:
        break;
    }

    // Select the color
    switch(_u8CellColor)
    {
    case E_CELL_COLOR_GREEN:
        color = QColor("#006400"); // Dark green code
        cellFormat.setPatternBackgroundColor(color);
        break;
    case E_CELL_COLOR_GRAY:
        color = QColor(Qt::gray);
        cellFormat.setPatternBackgroundColor(color);
        break;
    case E_CELL_COLOR_RED:
        color = QColor(Qt::red);
        cellFormat.setPatternBackgroundColor(color);
        break;
    case E_CELL_COLOR_DEFAULT:
    default:
        break;
    }

    // Select the color
    switch(_u8CellBorder)
    {
    case E_CELL_BORDER_ALL_THIN:
        cellFormat.setBorderStyle(Format::BorderThin);
        break;
    case E_CELL_BORDER_ALL_MEDIUM:
        cellFormat.setBorderStyle(Format::BorderMedium);
        break;
    case E_CELL_BORDER_TOP_THICK:
        cellFormat.setTopBorderStyle(Format::BorderThick);
        break;
    case E_CELL_BORDER_DEFAULT:
    default:
        break;
    }

    // Select the font size
    switch(_u8CellFontSize)
    {
    case E_CELL_FONT_SIZE_BIG:
        cellFormat.setFontSize(TITLE_FONT_SIZE);
        break;
    case E_CELL_FONT_SIZE_DEFAULT:
    default:
        break;
    }

    return cellFormat;
}
