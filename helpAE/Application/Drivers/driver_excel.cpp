#include "driver_excel.h"
#include <QStandardPaths>
#include "text_utils.h"
#include "common.h"
#include <QSettings>
#include <QVariant>
#include "mgt_modeldata.hpp"

#define OVERVIEW_SHEET (0)
#define OFFSET_ROW_EXCEL_2 (2)
#define OFFSET_ROW_EXCEL_4 (4)
#define OFFSET_ROW_ARRAY_QUARTER (6)
#define OFFSET_COL_ARRAY (7)
#define MAX_DAYS_IN_MONTH  (31)
#define MINIMUM_DAY_WARNING (30)
#define TVA_PERCENT (0.2)
#define EXCEL_TEXT_DEFAULT       (getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_DEFAULT))
#define EXCEL_TEXT_BOLD          (getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN))
#define EXCEL_TEXT_NORMAL        (getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN))
#define EXCEL_TEXT_NORMAL_GREEN  (getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GREEN, E_CELL_BORDER_ALL_THIN))
#define EXCEL_TEXT_NORMAL_GRAY   (getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GRAY, E_CELL_BORDER_ALL_THIN))
#define EXCEL_TEXT_BOLD_22       (getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_DEFAULT, E_CELL_FONT_SIZE_BIG))
#define FONT_SIZE_22 (22)
#define DATA_IN_EUROS(data) (QString::number(data) + " €")

using namespace QXlsx;

Driver_Excel::Driver_Excel()
{
    sOutputFolderPath = NULL;

    u16Row = 1;
    u16Col = 1;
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
    uint16_t _u16CurrentYear = QDate::currentDate().year();

    // Reinit var.
    u16Col = 1;
    u16Row = 1;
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

    // Create the overview sheet for current year
    setOverviewSheet(_u16CurrentYear);

    // Check all years
    for(uint16_t _u16Year : _qListYears)
    {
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

            _pExcel->write(u16Row, u16Col, asMonth[(sUserBillData.u8Month - 1)], EXCEL_TEXT_BOLD_22);
            u16Row += OFFSET_ROW_EXCEL_2;

            writeDaysWorked(sUserBillData.u16Year, sUserBillData.u8Month, sUserBillData.dDaysListMorning, sUserBillData.dDaysListAfternoon);
            writeInFile(KEY_JOURTRAVAILLES, QString::number(sUserBillData.dWorkDays) + " " + TEXT_DAYS);
            writeInFile(KEY_TJM, DATA_IN_EUROS(sUserBillData.u16TJM));
            writeInFile(TEXT_TOTAL, DATA_IN_EUROS(sUserBillData.u32TotalMonth));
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
        u16Row = 1;
        u16Col = 1;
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
    _pExcel->write((u16Row + 1), u16Col, TEXT_MORNING, EXCEL_TEXT_NORMAL);
    _pExcel->write((u16Row + 2), u16Col, TEXT_AFTERNOON, EXCEL_TEXT_NORMAL);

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
        _pExcel->write(u16Row + 1, (u16Col + _u8Day), "", EXCEL_TEXT_NORMAL);
        _pExcel->write(u16Row + 2, (u16Col + _u8Day), "", EXCEL_TEXT_NORMAL);

        // Only for the week (not saturday and sunday)
        if(_u8DayOfWeek < WEEK_END_DAY)
        {
            // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
            if((_u64DaysWorkedMorning >> (_u8Day - 1)) & 0x01)
            {
                // If yes, write green into the excel under the corresponding day
                _pExcel->write(u16Row + 1, (u16Col + _u8Day), "", EXCEL_TEXT_NORMAL_GREEN);
            }
            else
            {
                // If not, write red into the excel under the corresponding day
                _pExcel->write(u16Row + 1, (u16Col + _u8Day), "", EXCEL_TEXT_NORMAL_GRAY);
            }

            // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
            if((_u64DaysWorkedAfternoon >> (_u8Day - 1)) & 0x01)
            {
                // If yes, write green into the excel under the corresponding day
                _pExcel->write(u16Row + 2, (u16Col + _u8Day), "", EXCEL_TEXT_NORMAL_GREEN);
            }
            else
            {
                // If yes, write red into the excel under the corresponding day
                _pExcel->write(u16Row + 2, (u16Col + _u8Day), "", EXCEL_TEXT_NORMAL_GRAY);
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
    uint32_t _dTotalDaysYear = 0;
    uint32_t _dTotalMonthYear = 0;
    double _dNetVl = 0;
    double _dNetNormal = 0;
    uint8_t _u8MonthsNb = 0;

    // Create the excel sheet
    _pExcel->addSheet(TEXT_OVERVIEW);
    _pExcel->selectSheet(TEXT_OVERVIEW);

    // Set the array for all months and quarters
    _u8MonthsNb = setArrayYear(_u16Year);
    setArrayQuarter(_u16Year, _u8MonthsNb);

    // Merge the cells to print the year
    QXlsx::CellRange range(u16Row, u16Col, u16Row, (u16Col + OFFSET_ROW_EXCEL_4));
    _pExcel->mergeCells(range);
    _pExcel->write(u16Row, u16Col, _u16Year, EXCEL_TEXT_BOLD_22);

    // Increment row 1 time for the next datas
    u16Row++;

    // Write the basic datas for the future array
    _qslTitles = {TEXT_DAYS, TEXT_CA, TEXT_NET_WAGE_VL, TEXT_NET_WAGE, TEXT_BILL_TERM};
    writeInFile(_qslTitles, EXCEL_TEXT_BOLD);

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

        _dNetVl = sUserBillData.u32TotalMonth - (sUserBillData.u32TotalMonth * (sUserBillData.dUrsaff + sUserBillData.dVl)) - sUserBillData.u16Costs;
        _dNetNormal = sUserBillData.u32TotalMonth - (sUserBillData.u32TotalMonth * (sUserBillData.dUrsaff + sUserBillData.dTaxeRate)) - sUserBillData.u16Costs;

        // Merge the cells to print the current month
        QXlsx::CellRange range(u16Row, u16Col, u16Row, (u16Col + OFFSET_ROW_EXCEL_4));
        _pExcel->mergeCells(range);
        _pExcel->write(u16Row, u16Col, asMonth[(sUserBillData.u8Month - 1)], EXCEL_TEXT_BOLD);
        u16Row++;

        _pExcel->write(u16Row, u16Col, sUserBillData.dWorkDays, EXCEL_TEXT_NORMAL);
        _pExcel->write(u16Row, (u16Col + 1), DATA_IN_EUROS(sUserBillData.u32TotalMonth), EXCEL_TEXT_NORMAL_GREEN);
        _pExcel->write(u16Row, (u16Col + 2), DATA_IN_EUROS(_dNetVl), EXCEL_TEXT_NORMAL);
        _pExcel->write(u16Row, (u16Col + 3), DATA_IN_EUROS(_dNetNormal), EXCEL_TEXT_NORMAL_GRAY);
        _pExcel->write(u16Row, (u16Col + 4), sUserBillData.sBillTerm, EXCEL_TEXT_NORMAL);
        u16Row++;
    }

    u16Row++;

    // Set the value with the month gap to be more realistic
    _dTotalDaysYear = Driver_SQL::getTotalDaysByYearAndGap(_u16Year);
    _dTotalMonthYear = Driver_SQL::getTotalMonthByYearAndGap(_u16Year);

    _pExcel->write(u16Row, u16Col, TEXT_DAYS_TOTAL_IN + QString::number(_u16Year), EXCEL_TEXT_BOLD);
    _pExcel->write(u16Row, (u16Col + 1), _dTotalDaysYear, EXCEL_TEXT_NORMAL);
    u16Row++;

    // Write the number of days remaining for the year before you exceed
    _pExcel->write(u16Row, u16Col, TEXT_DAYS_BEFORE_OVER, EXCEL_TEXT_BOLD);
    // Write it in red if <= MINIMUM_DAY_WARNING
    if(((sUserBillData.u32MaxAE / sUserBillData.u16TJM) - _dTotalDaysYear) <= MINIMUM_DAY_WARNING)
    {
        _pExcel->write(u16Row, (u16Col + 1), ((sUserBillData.u32MaxAE / sUserBillData.u16TJM) - _dTotalDaysYear), getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_RED, E_CELL_BORDER_ALL_THIN));
    }
    else
    {
        _pExcel->write(u16Row, (u16Col + 1), ((sUserBillData.u32MaxAE / sUserBillData.u16TJM) - _dTotalDaysYear), EXCEL_TEXT_NORMAL);
    }

    u16Row++;

    _pExcel->write(u16Row, u16Col, TEXT_TOTAL_CA + QString::number(_u16Year), EXCEL_TEXT_BOLD);
    _pExcel->write(u16Row, (u16Col + 1), DATA_IN_EUROS(_dTotalMonthYear), EXCEL_TEXT_NORMAL);
    u16Row++;

    // At the end, resize all the columns to be easier to read
    _pExcel->autosizeColumnWidth();
    u16Row = 1;
    u16Col = 1;
}

uint8_t Driver_Excel::setArrayYear(uint16_t _u16Year)
{
    QList<sBillData> _qListData;
    QStringList _qslTitles;
    double _dData[E_ARRAY_NB] = { 0 };
    double _dTotalData[E_ARRAY_NB] = { 0 };
    uint8_t _u8MonthsNb = 0;

    // To not overwrite data in future moments
    u16Row = 2;
    u16Col = OFFSET_COL_ARRAY;

    // Write the basic datas for the future array
    _qslTitles = {"", TEXT_CA, TEXT_URSAFF, TEXT_TVA, TEXT_TAXES, TEXT_COSTS, KEY_TOTAL, TEXT_NET_WAGE};
    writeInFile(_qslTitles, EXCEL_TEXT_DEFAULT);

    // Check all months
    for(uint8_t _u8Month = 1; _u8Month <= NB_MONTH_IN_YEAR; _u8Month++)
    {
        // Get the data for the current month
        if(!poDriverSQL->getBillsFromGivenDateAndGap(_u16Year, _u8Month, _qListData))
        {
            _qListData.clear();
            continue;
        }

        // For all notebooks found, write their data into the file
        for (sBillData & _sUserBillData : _qListData)
        {
            _dData[E_ARRAY_EARNED_MONTH] += _sUserBillData.u32TotalMonth;
            _dData[E_ARRAY_URSAFF] += _sUserBillData.u32TotalMonth * _sUserBillData.dUrsaff;

            // Add TVA only if activated
            if(_sUserBillData.bIsTVA)
            {
                _dData[E_ARRAY_TVA] += _sUserBillData.u32TotalMonth * TVA_PERCENT;
            }
            else
            {
                _dData[E_ARRAY_TVA] += 0;
            }

            _dData[E_ARRAY_TAXES] += _sUserBillData.u32TotalMonth * _sUserBillData.dTaxeRate;
            _dData[E_ARRAY_COST] += _sUserBillData.u16Costs;
        }

        _dData[E_ARRAY_TOTAL] += _dData[E_ARRAY_URSAFF] + _dData[E_ARRAY_TVA] + _dData[E_ARRAY_TAXES] + _dData[E_ARRAY_COST];
        _dData[E_ARRAY_REST] += _dData[E_ARRAY_EARNED_MONTH] + _dData[E_ARRAY_TVA] - _dData[E_ARRAY_TOTAL];

        // Write the data into excel
        writeInFile(asMonth[(_u8Month - 1)], _dData, EXCEL_TEXT_NORMAL);

        // Store the data for the total
        for(uint8_t _u8I = 0; _u8I < E_ARRAY_NB; _u8I++)
        {
            _dTotalData[_u8I] += _dData[_u8I];
        }

        _u8MonthsNb++;

        // Reset values for the next occurences
        _qListData.clear();
        memset(_dData, 0, sizeof(double[E_ARRAY_NB]));
    }

    // Write the total and mean data at the end of the table
    writeInFile(TEXT_TOTAL, _dTotalData, EXCEL_TEXT_BOLD);

    // Prepare the data to be a mean for the current year
    for(uint8_t _u8I = 0; _u8I < E_ARRAY_NB; _u8I++)
    {
        _dTotalData[_u8I] /= _u8MonthsNb;
    }

    writeInFile(TEXT_MEAN, _dTotalData, EXCEL_TEXT_NORMAL);

    // Reset for next uses
    u16Row = 1;
    u16Col = 1;

    return _u8MonthsNb;
}

void Driver_Excel::setArrayQuarter(uint16_t _u16Year, uint8_t _u8MonthsNb)
{
    QList<sBillData> _qListData;
    QStringList _qslTitles;
    double _dData[E_ARRAY_NB] = { 0 };
    double _dTotalData[E_ARRAY_NB] = { 0 };
    double _dQuarterData[E_ARRAY_NB] = { 0 };
    uint8_t _u8Quarter = 1;

    // To not overwrite data in future moments
    u16Row = _u8MonthsNb + OFFSET_ROW_ARRAY_QUARTER;
    u16Col = OFFSET_COL_ARRAY;

    // Write the basic datas for the future array
    _qslTitles = {"", TEXT_CA, TEXT_URSAFF, TEXT_TVA, TEXT_TAXES, TEXT_COSTS, KEY_TOTAL, TEXT_NET_WAGE};
    writeInFile(_qslTitles, EXCEL_TEXT_DEFAULT);

    // Check all months
    for(uint8_t _u8Month = 1; _u8Month <= NB_MONTH_IN_YEAR; _u8Month++)
    {
        // Get the data for the current month
        if(!poDriverSQL->getBillsFromGivenDateAndGap(_u16Year, _u8Month, _qListData))
        {
            _qListData.clear();
            continue;
        }

        // For all notebooks found, write their data into the file
        for (sBillData & _sUserBillData : _qListData)
        {
            _dData[E_ARRAY_EARNED_MONTH] += _sUserBillData.u32TotalMonth;
            _dData[E_ARRAY_URSAFF] += _sUserBillData.u32TotalMonth * _sUserBillData.dUrsaff;

            // Add TVA only if activated
            if(_sUserBillData.bIsTVA)
            {
                _dData[E_ARRAY_TVA] += _sUserBillData.u32TotalMonth * TVA_PERCENT;
            }
            else
            {
                _dData[E_ARRAY_TVA] += 0;
            }

            _dData[E_ARRAY_TAXES] += _sUserBillData.u32TotalMonth * _sUserBillData.dTaxeRate;
            _dData[E_ARRAY_COST] += _sUserBillData.u16Costs;
        }

        _dData[E_ARRAY_TOTAL] += _dData[E_ARRAY_URSAFF] + _dData[E_ARRAY_TVA] + _dData[E_ARRAY_TAXES] + _dData[E_ARRAY_COST];
        _dData[E_ARRAY_REST] += _dData[E_ARRAY_EARNED_MONTH] + _dData[E_ARRAY_TVA] - _dData[E_ARRAY_TOTAL];

        // Check every quarter data
        if((_u8Quarter == 1 && _u8Month > 3) || (_u8Quarter == 2 && _u8Month > 6) || (_u8Quarter == 3 && _u8Month > 9))
        {
            writeInFile(TEXT_QUARTER + QString::number(_u8Quarter), _dQuarterData, EXCEL_TEXT_NORMAL);
            memset(_dQuarterData, 0, sizeof(_dQuarterData));
            _u8Quarter++;

            // In case there is a missing quarter into the year
            if((_u8Quarter == 2 && _u8Month > 6) || (_u8Quarter == 3 && _u8Month > 9))
            {
                writeInFile(TEXT_QUARTER + QString::number(_u8Quarter), _dQuarterData, EXCEL_TEXT_NORMAL);
                _u8Quarter++;
            }
        }

        // Set the data for next quarter and total to increment counter for multiples months
        for(uint8_t _u8K = 0; _u8K < E_ARRAY_NB; _u8K++)
        {
            _dTotalData[_u8K] += _dData[_u8K];
            _dQuarterData[_u8K] += _dData[_u8K];
        }

        // Reset values for the next occurences
        _qListData.clear();
        memset(_dData, 0, sizeof(_dData));
    }

    // Put this case, if month size is not 12
    while(_u8Quarter <= 4)
    {
        writeInFile(TEXT_QUARTER + QString::number(_u8Quarter), _dQuarterData, EXCEL_TEXT_NORMAL);
        memset(_dQuarterData, 0, sizeof(_dQuarterData));
        _u8Quarter++;
    }

    // Write the total and mean data at the end of the table
    writeInFile(TEXT_TOTAL, _dTotalData, EXCEL_TEXT_BOLD);

    // Reset for next uses
    u16Row = 1;
    u16Col = 1;
}

void Driver_Excel::writeInFile(QString _sData, QVariant _pvData)
{
    _pExcel->write(u16Row, u16Col, _sData, EXCEL_TEXT_BOLD);
    _pExcel->write(u16Row, (u16Col + 1), _pvData, EXCEL_TEXT_BOLD);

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
        _pExcel->write(u16Row, (u16Col + _u8I), _qslData[_u8I], EXCEL_TEXT_BOLD);
    }

    // Increment the row for the next call
    u16Row++;
}

void Driver_Excel::writeInFile(QString _sData, double _dData[E_ARRAY_NB], QXlsx::Format _fDataFormat)
{
    _pExcel->write(u16Row, u16Col, _sData, EXCEL_TEXT_BOLD);

    for(uint8_t _u8I = 0; _u8I < E_ARRAY_NB; _u8I++)
    {
        _pExcel->write(u16Row, (u16Col + _u8I + 1), DATA_IN_EUROS(_dData[_u8I]), _fDataFormat);
    }

    // Increment the row for the next call
    u16Row++;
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
        cellFormat.setFontSize(FONT_SIZE_22);
        break;
    case E_CELL_FONT_SIZE_DEFAULT:
    default:
        break;
    }

    return cellFormat;
}
