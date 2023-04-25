#include "converttoexcel.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonParseError>
#include "parsejson.h"
#include "QDir"
#include "text_utils.h"


#define OFFSET_ROW_EXCEL_3 (3)
#define OFFSET_ROW_EXCEL_4 (4)

using namespace QXlsx;

convertToExcel::convertToExcel()
{
    sOutputFolderPath = NULL;

    // Init variables here
    QString sFilePath = QDir::current().absolutePath() + "/" + "information_AE.json";
    jsonFile.setFileName(sFilePath);

    u16Row = 1;
    u16Col = 1;
}

convertToExcel::~convertToExcel()
{

}

bool convertToExcel::convert(void)
{
    bool _bResult = false;
    QByteArray jsonData;
    QJsonDocument jsonDoc;
    QJsonObject jsonObj;
    QJsonArray yearsArray;
    QJsonObject yearObj;
    QJsonArray monthsArray;
    QJsonObject monthObj;

    uint16_t _u16Year = 0;
    QString _sMonth = NULL;
    double _dWorkdays = 0;
    uint16_t _u16TJM = 0;
    uint16_t _u16Total = 0;
    double _dDaysListMorning = 0;
    double _dDaysListAfternoon = 0;
    uint64_t _u64DaysListMorning = 0;
    uint64_t _u64DaysListAfternoon = 0;
    uint8_t _u8Month = 0;

    // Reinit var.
    u16Col = 1;
    u16Row = 1;

    // If the file can't be open, return error
    if (!jsonFile.open(QIODevice::ReadOnly))
    {
        return _bResult;
    }

    jsonData = jsonFile.readAll();
    jsonFile.close();
    jsonDoc = QJsonDocument::fromJson(jsonData);

    // If the file has no object -> return error
    if (!jsonDoc.isObject())
    {
        return _bResult;
    }

    jsonObj = jsonDoc.object();

    // If years does not exist and/or is not an array
    if (!jsonObj.contains(KEY_YEARS) || !jsonObj[KEY_YEARS].isArray())
    {
        return _bResult;
    }

    yearsArray = jsonObj[KEY_YEARS].toArray();

    // Check all years
    foreach(const QJsonValue &yearValue, yearsArray)
    {
        // If a year is not an object, continue
        if (!yearValue.isObject())
        {
            continue;
        }

        yearObj = yearValue.toObject();

        // Verify if it is containing all keys
        if (!yearObj.contains(KEY_YEAR) || !yearObj.contains(KEY_MONTHS) || !yearObj[KEY_MONTHS].isArray())
        {
            continue;
        }

        _u16Year = yearObj[KEY_YEAR].toInt();
        monthsArray = yearObj[KEY_MONTHS].toArray();

        // Écrire l'année dans le fichier Excel
        excel.write(u16Row, u16Col, KEY_ANNEE);
        excel.write(u16Row, (u16Col + 1), TEXT_HYPHEN);
        excel.write(u16Row, (u16Col + 2), TEXT_HYPHEN);
        excel.write(u16Row, (u16Col + 3), _u16Year);

        // Increment the number line for next iteration
        u16Row += 2;

        // Check all months
        foreach(const QJsonValue &monthValue, monthsArray)
        {
            // Verify that month is an object
            if (!monthValue.isObject())
            {
                continue;
            }

            monthObj = monthValue.toObject();

            // Verify if it contains all the keys
            if (!monthObj.contains(KEY_MONTH) || !monthObj.contains(KEY_TJM) || !monthObj.contains(KEY_WORKDAYS)
                || !monthObj.contains(KEY_TOTAL) || !monthObj.contains(KEY_DAYS_LIST_MORNING) || !monthObj.contains(KEY_DAYS_LIST_AFTERNOON))
            {
                continue;
            }

            _sMonth = monthObj[KEY_MONTH].toString();
            _u16TJM = monthObj[KEY_TJM].toInt();
            _dWorkdays = monthObj[KEY_WORKDAYS].toDouble();
            _u16Total = monthObj[KEY_TOTAL].toInt();
            _dDaysListMorning = monthObj[KEY_DAYS_LIST_MORNING].toDouble();
            _dDaysListAfternoon = monthObj[KEY_DAYS_LIST_AFTERNOON].toDouble();
            _u64DaysListMorning = _dDaysListMorning;
            _u64DaysListAfternoon = _dDaysListAfternoon;
            _u8Month = MONTH_NAMES_EN.indexOf(_sMonth) + 1;


            // Write data into the xlsx file
            writeInFile(KEY_MOIS, _sMonth);

            /******** Write every days worked into schedule *******/
            QDate _qDate(_u16Year, _u8Month, FIRST_DAY_IN_MONTH);
            int daysInMonth = _qDate.daysInMonth();

            // For every days in the month
            for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= daysInMonth; _u8Day++)
            {
                // Get the current day and the day of the week
                QDate currentDate(_u16Year, _u8Month, _u8Day);
                int dayOfWeek = currentDate.dayOfWeek();

                // Get the day name and uppercase on the first case
                QString _sDayName = QLocale(QLocale::system()).dayName(dayOfWeek, QLocale::ShortFormat);
                QString _sDayWeek = (_sDayName.left(1).toUpper() + _sDayName.mid(1)) + " " + QString::number(_u8Day);
                excel.write(u16Row, (u16Col + _u8Day), _sDayWeek);

                // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
                if((_u64DaysListMorning >> (_u8Day - 1)) & 0x01)
                {
                    // If yes, write a X into the excel under the corresponding day
                    excel.write(u16Row + 1, (u16Col + _u8Day), TEXT_CROSS);
                }

                // We check in the days list if this day was worked (set -1 because days starts at 1 and not 0)
                if((_u64DaysListAfternoon >> (_u8Day - 1)) & 0x01)
                {
                    // If yes, write a X into the excel under the corresponding day
                    excel.write(u16Row + 2, (u16Col + _u8Day), TEXT_CROSS);
                }
            }
            /******** End of write every days worked into schedule *******/

            // Add 2 rows to not delete the content above
            u16Row += OFFSET_ROW_EXCEL_4;

            // Add the others data
            writeInFile(KEY_TJM, _u16TJM);
            writeInFile(KEY_JOURTRAVAILLES, _dWorkdays);
            writeInFile(KEY_TOTAL, _u16Total);

            // After every month set a line of --- to be easier to read
            for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= daysInMonth; _u8Day++)
            {
                excel.write(u16Row + 1, (u16Col + (_u8Day - 1)), TEXT_HYPHEN);
            }

            u16Row += OFFSET_ROW_EXCEL_3;
        }
    }

    // Create the path for the output file
    QString sFilePath = sOutputFolderPath + "/" + "information_AE.xlsx";
    excel.saveAs(sFilePath);
    _bResult = true;

    return _bResult;
}

void convertToExcel::writeInFile(QString _sData, QVariant _pvData)
{
    excel.write(u16Row, u16Col, _sData);
    excel.write(u16Row, (u16Col + 1), _pvData);
    u16Row++;
}

void convertToExcel::setOutputPath(QString _sOutputPath)
{
    sOutputFolderPath = _sOutputPath;
}
