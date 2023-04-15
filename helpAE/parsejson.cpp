#include "parsejson.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonParseError>
#include <QFile>

// Define constants for JSON keys
#define KEY_YEAR "year"
#define KEY_YEARS "years"
#define KEY_MONTHS "months"
#define KEY_MONTH "month"
#define KEY_WORKDAYS "workdays"
#define KEY_TJM "TJM"

// Define constants for month names
const QStringList MONTH_NAMES_EN = {
    "Janvier", "Février", "Mars", "Avril", "Mai", "Juin", "Juillet", "Août", "Septembre", "Octobre", "Novembre", "Décembre"
};

const QString sfilePath = "F:/Code/helpAE/test.json";

parseJson::parseJson()
{
    // Init variables here
    jsonFile.setFileName(sfilePath);
}

parseJson::~parseJson()
{

}

void parseJson::setData(sDataForJson _strData)
{
    bool yearFound = false;
    bool monthFound = false;
    QJsonDocument _sExistingJson;

    _sExistingJson = getJson();

    // Initialize the main objects
    QJsonObject rootObject = _sExistingJson.object();
    QJsonArray yearsArray = rootObject[KEY_YEARS].toArray();

    for (int i = 0; i < yearsArray.size(); i++)
    {
        QJsonObject yearObject = yearsArray[i].toObject();
        int year = yearObject[KEY_YEAR].toInt();

        if (year == _strData.u16Year)
        {
            yearFound = true;
            QJsonArray monthsArray = yearObject[KEY_MONTHS].toArray();

            for (int j = 0; j < monthsArray.size(); j++)
            {
                QJsonObject monthObject = monthsArray[j].toObject();
                QString sMonth = monthObject[KEY_MONTH].toString();

                if (sMonth == _strData.sMonth)
                {
                    if (monthObject.contains(KEY_WORKDAYS) && monthObject.contains(KEY_TJM))
                    {
                        // Update the existing month with new values
                        monthObject[KEY_WORKDAYS] = _strData.u8WorkDays;
                        monthObject[KEY_TJM] = QJsonValue(_strData.u16TJM);
                        monthsArray[j] = monthObject;
                        yearObject[KEY_MONTHS] = monthsArray;
                        yearsArray[i] = yearObject;
                        monthFound = true; // Marquer que le mois a été trouvé
                        break;
                    }
                }
            }

            if (!monthFound)
            {
                // Add the new values to the existing year
                QJsonObject monthObject;
                monthObject.insert(KEY_MONTH, QJsonValue(_strData.sMonth));
                monthObject[KEY_WORKDAYS] = _strData.u8WorkDays;
                monthObject[KEY_TJM] = QJsonValue(_strData.u16TJM);
                monthsArray.append(monthObject);
                yearObject[KEY_MONTHS] = monthsArray;
                yearsArray[i] = yearObject;
            }

            break;
        }
    }

    if (!yearFound)
    {
        // Add a new year with the month and values
        QJsonObject yearObject;
        yearObject[KEY_YEAR] = QJsonValue(_strData.u16Year);
        QJsonArray monthsArray;
        QJsonObject monthObject;
        monthObject.insert(KEY_MONTH, QJsonValue(_strData.sMonth));
        monthObject[KEY_WORKDAYS] = QJsonValue(_strData.u8WorkDays);
        monthObject[KEY_TJM] = QJsonValue(_strData.u16TJM);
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
