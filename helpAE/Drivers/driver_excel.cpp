#include "driver_excel.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonParseError>
#include <QStandardPaths>
#include "Utils/text_utils.h"
#include <QSettings>
#include <QVariant>

#define OFFSET_ROW_EXCEL_2 (2)
#define OFFSET_ROW_EXCEL_4 (4)
#define OFFSET_ROW_ARRAY_QUARTER (20)
#define OFFSET_COL_ARRAY (6)
#define MAX_DAYS_IN_MONTH  (31)
#define NB_MONTH_IN_YEAR  (12)

#define COTISATIONS_URSAFF (0.213) // 21.3%
#define COTISATIONS_VL (0.022) // 2.20%
#define FRAIS_ASSURANCE (50) // 50€
#define MAX_AE (77700)
#define IMPOTS_EUROS_A (10777) // Impots first grade
#define IMPOTS_EUROS_B (27478) // Impots grade 2
#define IMPOTS_PERCENT_A (0.11) // 11%
#define IMPOTS_PERCENT_B (0.3) // 30%
#define DEFAULT_TJM (400)

#define EARNED_MONTH (0)
#define URSAFF       (1)
#define TAXES        (2)
#define COST         (3)
#define TOTAL        (4)
#define REST         (5)
#define NB_MAX_ARRAY (6)

using namespace QXlsx;

Driver_Excel::Driver_Excel()
{
    sOutputFolderPath = NULL;

    // Init variables here
    QString sFilePath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/" + "information_AE.json";
    jsonFile.setFileName(sFilePath);

    u16Row = 1;
    u16Col = 1;

    dUrsaff = COTISATIONS_URSAFF;
    dVl = COTISATIONS_VL;
    u16Costs = FRAIS_ASSURANCE;
    u32MaxAE = MAX_AE;
}

Driver_Excel::~Driver_Excel()
{

}

bool Driver_Excel::convert(void)
{
//    bool _bResult = false;
//    QByteArray jsonData;
//    QJsonDocument jsonDoc;
//    QJsonObject jsonObj;
//    QJsonArray yearsArray;
//    QJsonObject yearObj;
//    QJsonArray monthsArray;
//    QJsonObject monthObj;

//    sDataForJson sJsonData;
//    uint16_t _u16Total = 0;
//    uint64_t _u64DaysListMorning = 0;
//    uint64_t _u64DaysListAfternoon = 0;
//    uint8_t _u8Month = 0;

//    // Reinit var.
//    u16Col = 1;
//    u16Row = 1;
//    memset(&sJsonData, 0, sizeof(sJsonData));

//    _pExcel = new QXlsx::Document();

//    // If the file can't be open, return error
//    if (!jsonFile.open(QIODevice::ReadOnly))
//    {
//        delete _pExcel;
//        return _bResult;
//    }

//    jsonData = jsonFile.readAll();
//    jsonFile.close();
//    jsonDoc = QJsonDocument::fromJson(jsonData);

//    // If the file has no object -> return error
//    if (!jsonDoc.isObject())
//    {
//        delete _pExcel;
//        return _bResult;
//    }

//    jsonObj = jsonDoc.object();

//    // If years does not exist and/or is not an array
//    if (!jsonObj.contains(KEY_YEARS) || !jsonObj[KEY_YEARS].isArray())
//    {
//        delete _pExcel;
//        return _bResult;
//    }

//    yearsArray = jsonObj[KEY_YEARS].toArray();

//    // Create the overview sheet for current year
//    setOverviewSheet(yearsArray);

//    // Check all years
//    foreach(const QJsonValue &yearValue, yearsArray)
//    {
//        // If a year is not an object, continue
//        if (!yearValue.isObject())
//        {
//            continue;
//        }

//        yearObj = yearValue.toObject();

//        // Verify if it is containing all keys
//        if (!yearObj.contains(KEY_YEAR) || !yearObj.contains(KEY_MONTHS) || !yearObj[KEY_MONTHS].isArray())
//        {
//            continue;
//        }

//        sJsonData.u16Year = yearObj[KEY_YEAR].toInt();
//        monthsArray = yearObj[KEY_MONTHS].toArray();

//        // Write the data in the new sheet
//        _pExcel->addSheet(QString::number(sJsonData.u16Year));
//        _pExcel->selectSheet(QString::number(sJsonData.u16Year));

//        // Check all months
//        foreach(const QJsonValue &monthValue, monthsArray)
//        {
//            // Verify that month is an object
//            if (!monthValue.isObject())
//            {
//                continue;
//            }

//            monthObj = monthValue.toObject();

//            // Verify if it contains all the keys
//            if (!monthObj.contains(KEY_MONTH) || !monthObj.contains(KEY_TJM) || !monthObj.contains(KEY_WORKDAYS)
//                || !monthObj.contains(KEY_TOTAL) || !monthObj.contains(KEY_DAYS_LIST_MORNING) || !monthObj.contains(KEY_DAYS_LIST_AFTERNOON))
//            {
//                continue;
//            }

//            // Get all the value from the JSON file to fill the Excel later
//            sJsonData.sMonth = monthObj[KEY_MONTH].toString();
//            sJsonData.u16TJM = monthObj[KEY_TJM].toInt();
//            sJsonData.dWorkDays = monthObj[KEY_WORKDAYS].toDouble();
//            _u16Total = monthObj[KEY_TOTAL].toInt();
//            sJsonData.dDaysListMorning = monthObj[KEY_DAYS_LIST_MORNING].toDouble();
//            sJsonData.dDaysListAfternoon = monthObj[KEY_DAYS_LIST_AFTERNOON].toDouble();
//            _u64DaysListMorning = sJsonData.dDaysListMorning;
//            _u64DaysListAfternoon = sJsonData.dDaysListAfternoon;
//            _u8Month = MONTH_NAMES_EN.indexOf(sJsonData.sMonth) + 1;

//            // Write data into the xlsx file
//            writeInFile(KEY_MOIS, sJsonData.sMonth, "");
//            writeDaysWorked(sJsonData.u16Year, _u8Month, _u64DaysListMorning, _u64DaysListAfternoon);
//            writeInFile(KEY_JOURTRAVAILLES, sJsonData.dWorkDays, TEXT_DAYS);
//            writeInFile(KEY_TJM, sJsonData.u16TJM, TEXT_EUROS);
//            writeInFile(KEY_TOTAL, _u16Total, TEXT_EUROS);

//            // After every month set a thick top border to be easier to read
//            for (uint8_t _u8Day = 0; _u8Day <= MAX_DAYS_IN_MONTH; _u8Day++)
//            {
//                _pExcel->write(u16Row + 1, (u16Col + (_u8Day)), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_TOP_THICK));
//            }

//            u16Row += OFFSET_ROW_EXCEL_2;
//        }

//        // At the end, resize all the columns to be easier to read
//        _pExcel->autosizeColumnWidth();
//        u16Row = 1;
//        u16Col = 1;
//    }

//    // Select the first sheet for the users
//    _pExcel->selectSheet(0);

//    // Create the path for the output file
//    QString sFilePath = sOutputFolderPath + "/" + "information_AE.xlsx";
//    _pExcel->saveAs(sFilePath);
//    _bResult = true;

//    // Delete the pointer at the end
//    delete _pExcel;

//    return _bResult;
//}

//void convertToExcel::writeDaysWorked(uint16_t _u16Year, uint8_t _u8Month, uint64_t _u64DaysWorkedMorning, uint64_t _u64DaysWorkedAfternoon)
//{
//    // Write the morning and afternoon for the future list
//    _pExcel->write((u16Row + 1), u16Col, TEXT_MORNING, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//    _pExcel->write((u16Row + 2), u16Col, TEXT_AFTERNOON, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

//    /******** Write every days worked into schedule *******/
//    QDate _qDate(_u16Year, _u8Month, FIRST_DAY_IN_MONTH);
//    uint8_t _u8DaysInMonth = _qDate.daysInMonth();

//    // For every days in the month
//    for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= _u8DaysInMonth; _u8Day++)
//    {
//        // Get the current day and the day of the week
//        QDate currentDate(_u16Year, _u8Month, _u8Day);
//        uint8_t _u8DayOfWeek = currentDate.dayOfWeek();

//        // Get the day name and uppercase on the first case
//        QString _sDayName = QLocale(QLocale::system()).dayName(_u8DayOfWeek, QLocale::ShortFormat);
//        QString _sDayWeek = (_sDayName.left(1).toUpper() + _sDayName.mid(1)) + " " + QString::number(_u8Day);
//        _pExcel->write(u16Row, (u16Col + _u8Day), _sDayWeek, getCellFormat(E_CELL_FORMAT_ITALIC, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

//        // For every day, set the border to thin
//        _pExcel->write(u16Row + 1, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//        _pExcel->write(u16Row + 2, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

//        // Only for the week (not saturday and sunday)
//        if(_u8DayOfWeek < WEEK_END_DAY)
//        {
//            // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
//            if((_u64DaysWorkedMorning >> (_u8Day - 1)) & 0x01)
//            {
//                // If yes, write green into the excel under the corresponding day
//                _pExcel->write(u16Row + 1, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GREEN, E_CELL_BORDER_ALL_THIN));
//            }
//            else
//            {
//                // If not, write red into the excel under the corresponding day
//                _pExcel->write(u16Row + 1, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GRAY, E_CELL_BORDER_ALL_THIN));
//            }

//            // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
//            if((_u64DaysWorkedAfternoon >> (_u8Day - 1)) & 0x01)
//            {
//                // If yes, write green into the excel under the corresponding day
//                _pExcel->write(u16Row + 2, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GREEN, E_CELL_BORDER_ALL_THIN));
//            }
//            else
//            {
//                // If yes, write red into the excel under the corresponding day
//                _pExcel->write(u16Row + 2, (u16Col + _u8Day), "", getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GRAY, E_CELL_BORDER_ALL_THIN));
//            }
//        }
//    }

//    // Add 4 rows to not delete the content above
//    u16Row += OFFSET_ROW_EXCEL_4;
}

void Driver_Excel::setOverviewSheet(QJsonArray _qjaYears)
{
//    uint16_t _u16CurrentYear = QDate::currentDate().year();
//    double _dTotalYear = 0;
//    double _dTotalDaysYear = 0;
//    double _dWorkDays = 0;
//    double _dTotalMonth = 0;
//    double _dNetVl = 0;
//    double _dNetNormal = 0;
//    QString _sMonthName = "";
//    uint16_t _u16TJM = DEFAULT_TJM;

//    // Create the excel sheet
//    _pExcel->addSheet(TEXT_OVERVIEW);
//    _pExcel->selectSheet(TEXT_OVERVIEW);

//    // Set the array for all months and quarters
//    setArrayYear(_qjaYears);
//    setArrayQuarter(_qjaYears);

//    // Merge the cells to print the year
//    QXlsx::CellRange range(u16Row, u16Col, u16Row, (u16Col + 3));
//    _pExcel->mergeCells(range);
//    _pExcel->write(u16Row, u16Col, _u16CurrentYear, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//    u16Row++;

//    // Write the basic datas for the future array
//    _pExcel->write(u16Row, u16Col, TEXT_DAYS, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//    _pExcel->write(u16Row, (u16Col + 1), TEXT_CA, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//    _pExcel->write(u16Row, (u16Col + 2), TEXT_NET_VL, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//    _pExcel->write(u16Row, (u16Col + 3), TEXT_NORMAL, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//    u16Row++;

//    // Search for the current year into the JSON
//    for (uint8_t _u8I = 0; _u8I < _qjaYears.size(); _u8I++)
//    {
//        QJsonObject yearObject = _qjaYears[_u8I].toObject();
//        uint16_t _u16Year = yearObject.value(KEY_YEAR).toInt();

//        // If current year is found
//        if (_u16CurrentYear == _u16Year)
//        {
//            QJsonArray monthsArray = yearObject.value(KEY_MONTHS).toArray();

//            // For every month, get the information to print
//            for (uint8_t _u8J = 0; _u8J < monthsArray.size(); _u8J++)
//            {
//                QJsonObject _qjoMonth = monthsArray[_u8J].toObject();
//                _sMonthName = _qjoMonth.value(KEY_MONTH).toString();
//                _dWorkDays = _qjoMonth.value(KEY_WORKDAYS).toDouble();
//                _dTotalMonth = _qjoMonth.value(KEY_TOTAL).toDouble();
//                _u16TJM = _qjoMonth.value(KEY_TJM).toInt();

//                _dNetVl = _dTotalMonth - (_dTotalMonth * (dUrsaff + dVl)) - u16Costs;
//                _dNetNormal = _dTotalMonth * (1 - dUrsaff) - (((IMPOTS_EUROS_B - IMPOTS_EUROS_A) * IMPOTS_PERCENT_A + (u32MaxAE * 0.66 - IMPOTS_EUROS_B) * IMPOTS_PERCENT_B) / 12) - u16Costs;

//                // Merge the cells to print the current month
//                _pExcel->write(u16Row, u16Col, _sMonthName, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//                QXlsx::CellRange range(u16Row, u16Col, u16Row, (u16Col + 3));
//                _pExcel->mergeCells(range);
//                u16Row++;

//                _pExcel->write(u16Row, u16Col, _dWorkDays, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//                _pExcel->write(u16Row, (u16Col + 1), _dTotalMonth, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//                _pExcel->write(u16Row, (u16Col + 2), _dNetVl, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GREEN, E_CELL_BORDER_ALL_THIN));
//                _pExcel->write(u16Row, (u16Col + 3), _dNetNormal, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_GRAY, E_CELL_BORDER_ALL_THIN));
//                u16Row++;

//                // Add the total for the year
//                _dTotalYear += _dTotalMonth;
//                _dTotalDaysYear += _dWorkDays;
//            }
//        }
//    }
//    // Increment row for the iteration
//    u16Row++;

//    _pExcel->write(u16Row, u16Col, TEXT_DAYS_TOTAL_IN + QString::number(_u16CurrentYear), getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//    _pExcel->write(u16Row, (u16Col + 1), _dTotalDaysYear, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

//    // Check if you did not work too much this month
//    if((_dTotalDaysYear * _u16TJM) > u32MaxAE)
//    {
//        // Write the excedant of days this year
//        _pExcel->write(u16Row, (u16Col + 2), (_dTotalDaysYear - (u32MaxAE / _u16TJM)), getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_RED, E_CELL_BORDER_ALL_THIN));
//    }

//    u16Row++;

//    _pExcel->write(u16Row, u16Col, TEXT_TOTAL_CA + QString::number(_u16CurrentYear), getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//    _pExcel->write(u16Row, (u16Col + 1), _dTotalYear, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
//    u16Row++;

//    // At the end, resize all the columns to be easier to read
//    _pExcel->autosizeColumnWidth();
//    u16Row = 1;
//    u16Col = 1;
}

void Driver_Excel::setArrayYear(QJsonArray _qjaYears)
{
//    uint16_t _u16CurrentYear = QDate::currentDate().year();
//    QString _sMonthName = "";
//    double _dData[NB_MAX_ARRAY] = { 0 };
//    double _dTotalData[NB_MAX_ARRAY] = { 0 };

//    // To not overwrite data in future moments
//    u16Col = OFFSET_COL_ARRAY;

//    // Write the basic datas for the future array
//    writeInFile("", TEXT_CA, TEXT_URSAFF, TEXT_TAXES, TEXT_COSTS, KEY_TOTAL, TEXT_NET);

//    // Search for the current year into the JSON
//    for (uint8_t _u8I = 0; _u8I < _qjaYears.size(); _u8I++)
//    {
//        QJsonObject yearObject = _qjaYears[_u8I].toObject();
//        uint16_t _u16Year = yearObject.value(KEY_YEAR).toInt();

//        // If current year is found
//        if (_u16CurrentYear == _u16Year)
//        {
//            QJsonArray monthsArray = yearObject.value(KEY_MONTHS).toArray();

//            // For every month, get the information to print
//            for (uint8_t _u8J = 0; _u8J < monthsArray.size(); _u8J++)
//            {
//                QJsonObject _qjoMonth = monthsArray[_u8J].toObject();
//                _sMonthName = _qjoMonth.value(KEY_MONTH).toString();
//                _dData[EARNED_MONTH] = _qjoMonth.value(KEY_TOTAL).toDouble();
//                _dData[URSAFF] = _dData[EARNED_MONTH] * dUrsaff;
//                _dData[TAXES] = _dData[EARNED_MONTH] * dVl;
//                _dData[COST] = u16Costs;
//                _dData[TOTAL] = _dData[URSAFF] + _dData[TAXES] + _dData[COST];
//                _dData[REST] = _dData[EARNED_MONTH] - _dData[TOTAL];

//                // Write the data into excel
//                writeInFile(_sMonthName, _dData[EARNED_MONTH], _dData[URSAFF], _dData[TAXES], _dData[COST], _dData[TOTAL], _dData[REST]);

//                // Store the data for the total
//                for(uint8_t _u8K = 0; _u8K < NB_MAX_ARRAY; _u8K++)
//                {
//                    _dTotalData[_u8K] += _dData[_u8K];
//                }
//            }
//        }
//    }

//    // Write the total and mean data at the end of the table
//    writeInFile(KEY_TOTAL, _dTotalData[EARNED_MONTH], _dTotalData[URSAFF], _dTotalData[TAXES], _dTotalData[COST], _dTotalData[TOTAL], _dTotalData[REST]);

//    // Prepare the data to be a mean for the current year
//    for(uint8_t _u8K = 0; _u8K < NB_MAX_ARRAY; _u8K++)
//    {
//        _dTotalData[_u8K] /= NB_MONTH_IN_YEAR;
//    }

//    writeInFile(TEXT_MEAN, _dTotalData[EARNED_MONTH], _dTotalData[URSAFF], _dTotalData[TAXES], _dTotalData[COST], _dTotalData[TOTAL], _dTotalData[REST]);

//    // Reset for next uses
//    u16Row = 1;
//    u16Col = 1;
}

void Driver_Excel::setArrayQuarter(QJsonArray _qjaYears)
{
//    uint16_t _u16CurrentYear = QDate::currentDate().year();
//    QString _sMonthName = "";
//    double _dData[NB_MAX_ARRAY] = { 0 };
//    double _dTotalData[NB_MAX_ARRAY] = { 0 };
//    double _dQuarterData[NB_MAX_ARRAY] = { 0 };
//    uint8_t _u8Quarter = 1;

//    // To not overwrite data in future moments
//    u16Row = OFFSET_ROW_ARRAY_QUARTER;
//    u16Col = OFFSET_COL_ARRAY;

//    // Write the basic datas for the future array
//    writeInFile("", TEXT_CA, TEXT_URSAFF, TEXT_TAXES, TEXT_COSTS, KEY_TOTAL, TEXT_NET);

//    // Search for the current year into the JSON
//    for (uint8_t _u8I = 0; _u8I < _qjaYears.size(); _u8I++)
//    {
//        QJsonObject yearObject = _qjaYears[_u8I].toObject();
//        uint16_t _u16Year = yearObject.value(KEY_YEAR).toInt();

//        // If current year is found
//        if (_u16CurrentYear == _u16Year)
//        {
//            QJsonArray monthsArray = yearObject.value(KEY_MONTHS).toArray();

//            // For every month, get the information to print
//            for (uint8_t _u8J = 0; _u8J < monthsArray.size(); _u8J++)
//            {
//                // Calculate the data to set in the array
//                QJsonObject _qjoMonth = monthsArray[_u8J].toObject();
//                _sMonthName = _qjoMonth.value(KEY_MONTH).toString();
//                _dData[EARNED_MONTH] = _qjoMonth.value(KEY_TOTAL).toDouble();
//                _dData[URSAFF] = _dData[EARNED_MONTH] * dUrsaff;
//                _dData[TAXES] = _dData[EARNED_MONTH] * dVl;
//                _dData[COST] = u16Costs;
//                _dData[TOTAL] = _dData[URSAFF] + _dData[TAXES] + _dData[COST];
//                _dData[REST] = _dData[EARNED_MONTH] - _dData[TOTAL];

//                // Check every quarter data
//                if((_u8Quarter == 1 && MONTH_NAMES_EN.indexOf(_sMonthName) > 2) || (_u8Quarter == 2 && MONTH_NAMES_EN.indexOf(_sMonthName) > 5) ||
//                    (_u8Quarter == 3 && MONTH_NAMES_EN.indexOf(_sMonthName) > 8))
//                {
//                    writeInFile(TEXT_QUARTER + QString::number(_u8Quarter), _dQuarterData[EARNED_MONTH], _dQuarterData[URSAFF], _dQuarterData[TAXES],
//                                _dQuarterData[COST], _dQuarterData[TOTAL], _dQuarterData[REST]);
//                    memset(_dQuarterData, 0, sizeof(_dQuarterData));
//                    _u8Quarter++;

//                    // In case there is a missing quarter into the year
//                    if((_u8Quarter == 2 && MONTH_NAMES_EN.indexOf(_sMonthName) > 5) ||
//                        (_u8Quarter == 3 && MONTH_NAMES_EN.indexOf(_sMonthName) > 8))
//                    {
//                        writeInFile(TEXT_QUARTER + QString::number(_u8Quarter), _dQuarterData[EARNED_MONTH], _dQuarterData[URSAFF], _dQuarterData[TAXES],
//                                    _dQuarterData[COST], _dQuarterData[TOTAL], _dQuarterData[REST]);
//                        _u8Quarter++;
//                    }
//                }

//                // Set the data for next quarter and total to increment counter for multiples months
//                for(uint8_t _u8K = 0; _u8K < NB_MAX_ARRAY; _u8K++)
//                {
//                    _dTotalData[_u8K] += _dData[_u8K];
//                    _dQuarterData[_u8K] += _dData[_u8K];
//                }
//            }
//        }
//    }

//    // Put this case, if month size is not 12
//    while(_u8Quarter <= 4)
//    {
//        writeInFile(TEXT_QUARTER + QString::number(_u8Quarter), _dQuarterData[EARNED_MONTH], _dQuarterData[URSAFF], _dQuarterData[TAXES],
//                    _dQuarterData[COST], _dQuarterData[TOTAL], _dQuarterData[REST]);
//        memset(_dQuarterData, 0, sizeof(_dQuarterData));
//        _u8Quarter++ ;
//    }

//    // Write the total and mean data at the end of the table
//    writeInFile(KEY_TOTAL, _dTotalData[EARNED_MONTH], _dTotalData[URSAFF], _dTotalData[TAXES], _dTotalData[COST], _dTotalData[TOTAL], _dTotalData[REST]);

//    // Reset for next uses
//    u16Row = 1;
//    u16Col = 1;
//}

//void convertToExcel::writeInFile(QString _sData, QVariant _pvData, QVariant _pvData2)
//{
//    _pExcel->write(u16Row, u16Col, _sData, getCellFormat(E_CELL_FORMAT_BOLD));
//    _pExcel->write(u16Row, (u16Col + 1), _pvData, getCellFormat());
//    _pExcel->write(u16Row, (u16Col + 2), _pvData2, getCellFormat());

//    // Increment the row for the next call
//    u16Row++;
}

void Driver_Excel::writeInFile(QString _sData, QVariant _pvData, QVariant _pvData2, QVariant _pvData3, QVariant _pvData4, QVariant _pvData5, QVariant _pvData6)
{
    _pExcel->write(u16Row, u16Col, _sData, getCellFormat(E_CELL_FORMAT_BOLD, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 1), _pvData, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 2), _pvData2, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 3), _pvData3, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 4), _pvData4, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 5), _pvData5, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));
    _pExcel->write(u16Row, (u16Col + 6), _pvData6, getCellFormat(E_CELL_FORMAT_DEFAULT, E_CELL_COLOR_DEFAULT, E_CELL_BORDER_ALL_THIN));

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

void Driver_Excel::setOutputPath(QString _sOutputPath)
{
    sOutputFolderPath = _sOutputPath;
}

void Driver_Excel::setData(double _dUrsaff, double _dVl, uint16_t _u16Costs, uint32_t _u32MaxAE)
{
    dUrsaff = _dUrsaff;
    dVl = _dVl;
    u16Costs = _u16Costs;
    u32MaxAE = _u32MaxAE;
}
