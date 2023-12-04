#include "driver_excel.h"
#include <QStandardPaths>
#include "Utils/text_utils.h"
#include "Utils/common.h"
#include <QSettings>
#include <QVariant>
#include "Modeldatas/md_user_infos.h"

#define OFFSET_ROW_EXCEL_2 (2)
#define OFFSET_ROW_EXCEL_4 (4)
#define OFFSET_ROW_ARRAY_QUARTER (6)
#define OFFSET_COL_ARRAY (6)
#define MAX_DAYS_IN_MONTH  (31)
#define MINIMUM_DAY_WARNING (30)
#define TVA_PERCENT (0.2)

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

            // Write data into the xlsx file
            writeInFile(KEY_MOIS, asMonth[(sUserBillData.u8Month - 1)], "");
            writeDaysWorked(sUserBillData.u16Year, sUserBillData.u8Month, sUserBillData.dDaysListMorning, sUserBillData.dDaysListAfternoon);
            writeInFile(KEY_JOURTRAVAILLES, sUserBillData.dWorkDays, TEXT_DAYS);
            writeInFile(KEY_TJM, sUserBillData.u16TJM, TEXT_EUROS);
            writeInFile(TEXT_TOTAL, sUserBillData.u32TotalMonth, TEXT_EUROS);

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

    // Select the first sheet for the users
    _pExcel->selectSheet(0);

    // Create the path for the output file
    sOutputFolderPath = MD_User_Infos::loadFolderPath();
    QString sFilePath = sOutputFolderPath + "/" + "information_AE.xlsx";
    _pExcel->saveAs(sFilePath);
    _bResult = true;

    // Delete the pointer at the end
    delete _pExcel;

    return _bResult;
}

void Driver_Excel::writeDaysWorked(uint16_t _u16Year, uint8_t _u8Month, uint64_t _u64DaysWorkedMorning, uint64_t _u64DaysWorkedAfternoon)
{
    // Write the morning and afternoon for the future list
    _pExcel->write((u16Row + 1), u16Col, TEXT_MORNING, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write((u16Row + 2), u16Col, TEXT_AFTERNOON, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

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
        _pExcel->write(u16Row + 1, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
        _pExcel->write(u16Row + 2, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

        // Only for the week (not saturday and sunday)
        if(_u8DayOfWeek < WEEK_END_DAY)
        {
            // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
            if((_u64DaysWorkedMorning >> (_u8Day - 1)) & 0x01)
            {
                // If yes, write green into the excel under the corresponding day
                _pExcel->write(u16Row + 1, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GREEN, E_CELL_BORDER_ALL_THIN));
            }
            else
            {
                // If not, write red into the excel under the corresponding day
                _pExcel->write(u16Row + 1, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GRAY, E_CELL_BORDER_ALL_THIN));
            }

            // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
            if((_u64DaysWorkedAfternoon >> (_u8Day - 1)) & 0x01)
            {
                // If yes, write green into the excel under the corresponding day
                _pExcel->write(u16Row + 2, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GREEN, E_CELL_BORDER_ALL_THIN));
            }
            else
            {
                // If yes, write red into the excel under the corresponding day
                _pExcel->write(u16Row + 2, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GRAY, E_CELL_BORDER_ALL_THIN));
            }
        }
    }

    // Add 4 rows to not delete the content above
    u16Row += OFFSET_ROW_EXCEL_4;
}

void Driver_Excel::setOverviewSheet(uint16_t _u16Year)
{
    QSet<uint8_t> _qSetMonths;
    double _dTotalYear = 0;
    double _dTotalDaysYear = 0;
    double _dNetVl = 0;
    double _dNetNormal = 0;
    uint8_t _u8MonthsNb = 0;

    // Create the excel sheet
    _pExcel->addSheet(TEXT_OVERVIEW);
    _pExcel->selectSheet(TEXT_OVERVIEW);

    // Create the excel sheet
    _pExcel->addSheet(TEXT_OVERVIEW);
    _pExcel->selectSheet(TEXT_OVERVIEW);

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

    // Set the array for all months and quarters
    _u8MonthsNb = setArrayYear(_u16Year);
    setArrayQuarter(_u16Year, _u8MonthsNb);

    // Merge the cells to print the year
    QXlsx::CellRange range(u16Row, u16Col, u16Row, (u16Col + 3));
    _pExcel->mergeCells(range);
    _pExcel->write(u16Row, u16Col, _u16Year, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_DEFAULT));

    // Increment row 1 time for the next datas
    u16Row++;

    // Write the basic datas for the future array
    _pExcel->write(u16Row, u16Col, TEXT_DAYS, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 1), TEXT_CA, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 2), TEXT_NET_VL, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 3), TEXT_NORMAL, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    u16Row++;

    // Check all months
    for(uint8_t _u8Month : _qListMonths)
    {
        // Get the data for the current month
        sUserBillData = poDriverSQL->getBillFromGivenDate(_u16Year, _u8Month);

        _dNetVl = sUserBillData.u32TotalMonth - (sUserBillData.u32TotalMonth * (sUserBillData.dUrsaff + sUserBillData.dVl)) - sUserBillData.u16Costs;
        _dNetNormal = sUserBillData.u32TotalMonth * (1 - sUserBillData.dUrsaff) * (1 - sUserBillData.dTaxeRate) - sUserBillData.u16Costs;

        // Merge the cells to print the current month
        _pExcel->write(u16Row, u16Col, asMonth[(sUserBillData.u8Month - 1)], getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
        QXlsx::CellRange range(u16Row, u16Col, u16Row, (u16Col + 3));
        _pExcel->mergeCells(range);
        u16Row++;

        _pExcel->write(u16Row, u16Col, sUserBillData.dWorkDays, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
        _pExcel->write(u16Row, (u16Col + 1), QString::number(sUserBillData.u32TotalMonth) + " €", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
        _pExcel->write(u16Row, (u16Col + 2), QString::number(_dNetVl) + " €", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GREEN, E_CELL_BORDER_ALL_THIN));
        _pExcel->write(u16Row, (u16Col + 3), QString::number(_dNetNormal) + " €", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GRAY, E_CELL_BORDER_ALL_THIN));
        u16Row++;

        // Add the total for the year
        _dTotalYear += sUserBillData.u32TotalMonth;
        _dTotalDaysYear += sUserBillData.dWorkDays;
    }
    // Increment row for the iteration
    u16Row++;

    _pExcel->write(u16Row, u16Col, TEXT_DAYS_TOTAL_IN + QString::number(_u16Year), getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 1), _dTotalDaysYear, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

    u16Row++;

    // Write the number of days remaining for the year before you exceed
    _pExcel->write(u16Row, u16Col, TEXT_DAYS_BEFORE_OVER, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    // Write it in red if <= MINIMUM_DAY_WARNING
    if(((sUserBillData.u32MaxAE / sUserBillData.u16TJM) - _dTotalDaysYear) <= MINIMUM_DAY_WARNING)
    {
        _pExcel->write(u16Row, (u16Col + 1), ((sUserBillData.u32MaxAE / sUserBillData.u16TJM) - _dTotalDaysYear), getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_RED, E_CELL_BORDER_ALL_THIN));
    }
    else
    {
        _pExcel->write(u16Row, (u16Col + 1), ((sUserBillData.u32MaxAE / sUserBillData.u16TJM) - _dTotalDaysYear), getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    }

    u16Row++;

    _pExcel->write(u16Row, u16Col, TEXT_TOTAL_CA + QString::number(_u16Year), getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 1), QString::number(_dTotalYear) + " €", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    u16Row++;

    // At the end, resize all the columns to be easier to read
    _pExcel->autosizeColumnWidth();
    u16Row = 1;
    u16Col = 1;
}

uint8_t Driver_Excel::setArrayYear(uint16_t _u16Year)
{
    QList<sBillData> _qListData;
    double _dData[E_ARRAY_NB] = { 0 };
    double _dTotalData[E_ARRAY_NB] = { 0 };
    uint8_t _u8MonthsNb = 0;

    // To not overwrite data in future moments
    u16Col = OFFSET_COL_ARRAY;

    // Write the basic datas for the future array
    writeInFile("", TEXT_CA, TEXT_URSAFF, TEXT_TVA, TEXT_TAXES, TEXT_COSTS, KEY_TOTAL, TEXT_NET);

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
            _dData[E_ARRAY_TOTAL] += _dData[E_ARRAY_URSAFF] + _dData[E_ARRAY_TVA] + _dData[E_ARRAY_TAXES] + _dData[E_ARRAY_COST];
            _dData[E_ARRAY_REST] += _dData[E_ARRAY_EARNED_MONTH] + _dData[E_ARRAY_TVA] - _dData[E_ARRAY_TOTAL];
        }

        // Write the data into excel
        writeInFile(asMonth[(_u8Month - 1)], QString::number(_dData[E_ARRAY_EARNED_MONTH]) + " €", QString::number(_dData[E_ARRAY_URSAFF]) + " €", QString::number(_dData[E_ARRAY_TVA]) + " €", QString::number(_dData[E_ARRAY_TAXES]) + " €",
                                             QString::number(_dData[E_ARRAY_COST]) + " €", QString::number(_dData[E_ARRAY_TOTAL]) + " €", QString::number(_dData[E_ARRAY_REST]) + " €");

        // Store the data for the total
        for(uint8_t _u8I = 0; _u8I < E_ARRAY_NB; _u8I++)
        {
            _dTotalData[_u8I] += _dData[_u8I];
        }

        _u8MonthsNb++;

        // Reset values for the next occurences
        _qListData.clear();
        memset(_dData, 0, sizeof(_dData));
    }

    // Write the total and mean data at the end of the table
    writeInFile(TEXT_TOTAL, QString::number(_dTotalData[E_ARRAY_EARNED_MONTH]) + " €", QString::number(_dTotalData[E_ARRAY_URSAFF]) + " €", QString::number(_dTotalData[E_ARRAY_TVA]) + " €", QString::number(_dTotalData[E_ARRAY_TAXES]) + " €",
                            QString::number(_dTotalData[E_ARRAY_COST]) + " €", QString::number(_dTotalData[E_ARRAY_TOTAL]) + " €", QString::number(_dTotalData[E_ARRAY_REST]) + " €");

    // Prepare the data to be a mean for the current year
    for(uint8_t _u8I = 0; _u8I < E_ARRAY_NB; _u8I++)
    {
        _dTotalData[_u8I] /= NB_MONTH_IN_YEAR;
    }

    writeInFile(TEXT_MEAN, QString::number(_dTotalData[E_ARRAY_EARNED_MONTH]) + " €", QString::number(_dTotalData[E_ARRAY_URSAFF]) + " €", QString::number(_dTotalData[E_ARRAY_TVA]) + " €", QString::number(_dTotalData[E_ARRAY_TAXES]) + " €",
                           QString::number(_dTotalData[E_ARRAY_COST]) + " €", QString::number(_dTotalData[E_ARRAY_TOTAL]) + " €", QString::number(_dTotalData[E_ARRAY_REST]) + " €");

    // Reset for next uses
    u16Row = 1;
    u16Col = 1;

    return _u8MonthsNb;
}

void Driver_Excel::setArrayQuarter(uint16_t _u16Year, uint8_t _u8MonthsNb)
{
    QList<sBillData> _qListData;
    double _dData[E_ARRAY_NB] = { 0 };
    double _dTotalData[E_ARRAY_NB] = { 0 };
    double _dQuarterData[E_ARRAY_NB] = { 0 };
    uint8_t _u8Quarter = 1;

    // To not overwrite data in future moments
    u16Row = _u8MonthsNb + OFFSET_ROW_ARRAY_QUARTER;
    u16Col = OFFSET_COL_ARRAY;

    // Write the basic datas for the future array
    writeInFile("", TEXT_CA, TEXT_URSAFF, TEXT_TVA, TEXT_TAXES, TEXT_COSTS, KEY_TOTAL, TEXT_NET);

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
            _dData[E_ARRAY_TOTAL] += _dData[E_ARRAY_URSAFF] + _dData[E_ARRAY_TVA] + _dData[E_ARRAY_TAXES] + _dData[E_ARRAY_COST];
            _dData[E_ARRAY_REST] += _dData[E_ARRAY_EARNED_MONTH] + _dData[E_ARRAY_TVA] - _dData[E_ARRAY_TOTAL];
        }

        // Check every quarter data
        if((_u8Quarter == 1 && _u8Month > 3) || (_u8Quarter == 2 && _u8Month > 6) || (_u8Quarter == 3 && _u8Month > 9))
        {
            writeInFile(TEXT_QUARTER + QString::number(_u8Quarter), _dQuarterData[E_ARRAY_EARNED_MONTH], _dQuarterData[E_ARRAY_URSAFF], _dQuarterData[E_ARRAY_TVA],
                        _dQuarterData[E_ARRAY_TAXES], _dQuarterData[E_ARRAY_COST], _dQuarterData[E_ARRAY_TOTAL], _dQuarterData[E_ARRAY_REST]);
            memset(_dQuarterData, 0, sizeof(_dQuarterData));
            _u8Quarter++;

            // In case there is a missing quarter into the year
            if((_u8Quarter == 2 && _u8Month > 6) || (_u8Quarter == 3 && _u8Month > 9))
            {
                writeInFile(TEXT_QUARTER + QString::number(_u8Quarter), _dQuarterData[E_ARRAY_EARNED_MONTH], _dQuarterData[E_ARRAY_URSAFF], _dQuarterData[E_ARRAY_TVA],
                            _dQuarterData[E_ARRAY_TAXES], _dQuarterData[E_ARRAY_COST], _dQuarterData[E_ARRAY_TOTAL], _dQuarterData[E_ARRAY_REST]);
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
        writeInFile(TEXT_QUARTER + QString::number(_u8Quarter), _dQuarterData[E_ARRAY_EARNED_MONTH], _dQuarterData[E_ARRAY_URSAFF], _dQuarterData[E_ARRAY_TVA],
                    _dQuarterData[E_ARRAY_TAXES], _dQuarterData[E_ARRAY_COST], _dQuarterData[E_ARRAY_TOTAL], _dQuarterData[E_ARRAY_REST]);
        memset(_dQuarterData, 0, sizeof(_dQuarterData));
        _u8Quarter++;
    }

    // Write the total and mean data at the end of the table
    writeInFile(TEXT_TOTAL, _dTotalData[E_ARRAY_EARNED_MONTH], _dTotalData[E_ARRAY_URSAFF], _dQuarterData[E_ARRAY_TVA], _dTotalData[E_ARRAY_TAXES], _dTotalData[E_ARRAY_COST],
                            _dTotalData[E_ARRAY_TOTAL], _dTotalData[E_ARRAY_REST]);

    // Reset for next uses
    u16Row = 1;
    u16Col = 1;
}

void Driver_Excel::writeInFile(QString _sData, QVariant _pvData, QVariant _pvData2)
{
    _pExcel->write(u16Row, u16Col, _sData, getCellFormat(E_CELL_FORMAT_BOLD));
    _pExcel->write(u16Row, (u16Col + 1), _pvData, getCellFormat());
    _pExcel->write(u16Row, (u16Col + 2), _pvData2, getCellFormat());

    // Increment the row for the next call
    u16Row++;
}

void Driver_Excel::writeInFile(QString _sData, QVariant _pvData, QVariant _pvData2, QVariant _pvData3, QVariant _pvData4, QVariant _pvData5, QVariant _pvData6, QVariant _pvData7)
{
    _pExcel->write(u16Row, u16Col, _sData, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 1), _pvData, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 2), _pvData2, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 3), _pvData3, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 4), _pvData4, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 5), _pvData5, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 6), _pvData6, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 7), _pvData7, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

    // Increment the row for the next call
    u16Row++;
}

QXlsx::Format Driver_Excel::getCellFormat(uint8_t _u8CellFormat, uint8_t _u8CellColor, uint8_t _u8CellBorder)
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

    return cellFormat;
}
