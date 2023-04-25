#include "parsejson.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonParseError>
#include <QDir>
#include "text_utils.h"

parseJson::parseJson()
{
    // Init variables here
    QString sFilePath = QDir::current().absolutePath() + "/" + "information_AE.json";
    jsonFile.setFileName(sFilePath);
}

parseJson::~parseJson()
{

}

void parseJson::setData(sDataForJson _strData)
{
    bool _bYearFound = false;
    bool _bMonthFound = false;
    QJsonDocument _sExistingJson;
    QJsonObject yearObject;
    QJsonArray monthsArray;
    QJsonObject monthObject;

    _sExistingJson = getJson();

    // Initialize the main objects
    QJsonObject rootObject = _sExistingJson.object();
    QJsonArray yearsArray = rootObject[KEY_YEARS].toArray();

    for (uint32_t _i32I = 0; _i32I < yearsArray.size(); _i32I++)
    {
        yearObject = yearsArray[_i32I].toObject();
        uint16_t _u16Year = yearObject[KEY_YEAR].toInt();

        if (_u16Year == _strData.u16Year)
        {
            _bYearFound = true;
            QJsonArray monthsArray = yearObject[KEY_MONTHS].toArray();

            for (uint32_t _i32J = 0; _i32J < monthsArray.size(); _i32J++)
            {
                monthObject = monthsArray[_i32J].toObject();
                QString sMonth = monthObject[KEY_MONTH].toString();

                // If this is the same month & already contains TJM & Workdays
                if (sMonth == _strData.sMonth &&
                   (monthObject.contains(KEY_WORKDAYS) && monthObject.contains(KEY_TJM)))
                {
                        // Update the existing month with new values
                        monthObject[KEY_WORKDAYS] = _strData.dWorkDays;
                        monthObject[KEY_TJM] = _strData.u16TJM;
                        monthObject[KEY_TOTAL] = _strData.dWorkDays * _strData.u16TJM;
                        monthObject[KEY_DAYS_LIST_MORNING] = _strData.dDaysListMorning;
                        monthObject[KEY_DAYS_LIST_AFTERNOON] = _strData.dDaysListAfternoon;
                        monthsArray[_i32J] = monthObject;
                        yearObject[KEY_MONTHS] = monthsArray;
                        yearsArray[_i32I] = yearObject;

                        // Month is found
                        _bMonthFound = true;
                        break;
                }
            }

            if (!_bMonthFound)
            {
                // Add the new values to the existing year
                monthObject.insert(KEY_MONTH, QJsonValue(_strData.sMonth));
                monthObject[KEY_WORKDAYS] = _strData.dWorkDays;
                monthObject[KEY_TJM] = _strData.u16TJM;
                monthObject[KEY_TOTAL] = _strData.dWorkDays * _strData.u16TJM;
                monthObject[KEY_DAYS_LIST_MORNING] = _strData.dDaysListMorning;
                monthObject[KEY_DAYS_LIST_AFTERNOON] = _strData.dDaysListAfternoon;
                monthsArray.append(monthObject);

                yearObject[KEY_MONTHS] = monthsArray;
                yearsArray[_i32I] = yearObject;
            }

            break;
        }
    }

    if (!_bYearFound)
    {
        // Add a new year with the month and values
        yearObject[KEY_YEAR] = QJsonValue(_strData.u16Year);

        monthObject.insert(KEY_MONTH, QJsonValue(_strData.sMonth));
        monthObject[KEY_WORKDAYS] = _strData.dWorkDays;
        monthObject[KEY_TJM] = _strData.u16TJM;
        monthObject[KEY_TOTAL] = _strData.dWorkDays * _strData.u16TJM;
        monthObject[KEY_DAYS_LIST_MORNING] = _strData.dDaysListMorning;
        monthObject[KEY_DAYS_LIST_AFTERNOON] = _strData.dDaysListAfternoon;
        monthsArray.append(monthObject);

        yearObject[KEY_MONTHS] = monthsArray;
        yearsArray.append(yearObject);
    }

    rootObject[KEY_YEARS] = yearsArray;

    // Write the updated JSON to the file
    jsonFile.open(QIODevice::WriteOnly | QIODevice::Text);
    jsonFile.write(QJsonDocument(rootObject).toJson());
    jsonFile.close();
}

QJsonDocument parseJson::getJson(void)
{
    QJsonDocument _sResult;

    // Load the existing JSON from a file
    jsonFile.open(QIODevice::ReadOnly | QIODevice::Text);
    _sResult = QJsonDocument::fromJson(jsonFile.readAll());
    jsonFile.close();

    return _sResult;
}
