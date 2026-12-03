#include "parsejson.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonParseError>
#include <QStandardPaths>
#include <QDir>
#include "text_utils.h"

parseJson::parseJson()
{
    // Init variables here
    QString sFilePath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    QDir helpAEDirectory(sFilePath);

    if (!helpAEDirectory.exists())
    {
        helpAEDirectory.mkpath(sFilePath);
    }

    jsonFile.setFileName(sFilePath + "/" + "information_AE.json");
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

    // Write the updated JSON to the file and sort the json correctly
    jsonFile.open(QIODevice::WriteOnly | QIODevice::Text);
    jsonFile.write(sortJsonYearsAndMonths(QJsonDocument(rootObject)).toJson());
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

QJsonDocument parseJson::sortJsonYearsAndMonths(QJsonDocument _jsonDoc)
{
    QJsonObject rootObject;
    QJsonArray _qjaYears;

    // check if the input JSON document contains a valid object
    if (!_jsonDoc.isObject())
    {
        return QJsonDocument();
    }

    // extract root object from input JSON document
    rootObject = _jsonDoc.object();

    // Invalid JSON object: expected array of years
    if (!rootObject.contains(KEY_YEARS) || !rootObject.value(KEY_YEARS).isArray())
    {
        return QJsonDocument();
    }

    // extract array of years from root object
    _qjaYears = rootObject.value(KEY_YEARS).toArray();

    // sort the years in descending order
    for(uint8_t _u8I = 0; _u8I < _qjaYears.size(); _u8I++)
    {
        uint16_t _u16MaxIndex = _u8I;

        for(uint8_t _u8J = _u8I + 1; _u8J < _qjaYears.size(); _u8J++)
        {
            uint16_t _u16Year1 = _qjaYears[_u16MaxIndex].toObject().value(KEY_YEAR).toInt();
            uint16_t _u16Year2 = _qjaYears[_u8J].toObject().value(KEY_YEAR).toInt();

            // If the year is >, sort the index
            if(_u16Year2 > _u16Year1)
            {
                _u16MaxIndex = _u8J;
            }
        }

        // Swap the current year with the maximum year if needed
        if(_u8I != _u16MaxIndex)
        {
            QJsonValue _qjaTemp = _qjaYears[_u8I];
            _qjaYears[_u8I] = _qjaYears[_u16MaxIndex];
            _qjaYears[_u16MaxIndex] = _qjaTemp;
        }
    }

    // sort the months of each year in ascending order
    for (uint8_t _u8I = 0; _u8I < _qjaYears.size(); ++_u8I)
    {

        // check if the current year object contains a valid array of months
        if (!_qjaYears[_u8I].isObject() || !_qjaYears[_u8I].toObject().contains(KEY_MONTHS) || !_qjaYears[_u8I].toObject().value(KEY_MONTHS).isArray())
        {
            return QJsonDocument();
        }

        QJsonArray _qjaMonths = _qjaYears[_u8I].toObject().value(KEY_MONTHS).toArray();

        // trier les mois par ordre croissant avec leurs noms
        for (uint8_t _u8J = 0; _u8J < _qjaMonths.size(); ++_u8J)
        {
            for (uint8_t _u8K = _u8J + 1; _u8K < _qjaMonths.size(); ++_u8K)
            {
                // check if the current month and the next month are valid objects with a KEY_MONTH property
                if (!_qjaMonths[_u8J].isObject() || !_qjaMonths[_u8K].isObject() ||
                    !_qjaMonths[_u8J].toObject().contains(KEY_MONTH) || !_qjaMonths[_u8K].toObject().contains(KEY_MONTH))
                {
                    return QJsonDocument();
                }

                // Initialize each month and year for every iteration
                QString _sMonth1 = _qjaMonths[_u8J].toObject().value(KEY_MONTH).toString();
                QString _sMonth2 = _qjaMonths[_u8K].toObject().value(KEY_MONTH).toString();
                uint16_t _u16Year1 = _qjaYears[_u8I].toObject().value(KEY_YEAR).toInt();
                uint16_t _u16Year2 = _qjaYears[_u8I].toObject().value(KEY_YEAR).toInt();

                // check if the years of compared months are equal and compare the 2 months to replace it
                if (_u16Year1 == _u16Year2 && MONTH_NAMES_EN.indexOf(_sMonth1) > MONTH_NAMES_EN.indexOf(_sMonth2))
                {
                    QJsonValue _qjvTemp = _qjaMonths[_u8J];
                    _qjaMonths[_u8J] = _qjaMonths[_u8K];
                    _qjaMonths[_u8K] = _qjvTemp;
                }
            }
        }

        // update the array of months for the current year object
        QJsonObject yearObject = _qjaYears[_u8I].toObject();
        yearObject[KEY_MONTHS] = _qjaMonths;
        _qjaYears[_u8I] = yearObject;
    }

    // create a new JSON document with sorted years and months
    QJsonObject sortedRootObject = rootObject;
    sortedRootObject[KEY_YEARS] = _qjaYears;
    return QJsonDocument(sortedRootObject);
}
