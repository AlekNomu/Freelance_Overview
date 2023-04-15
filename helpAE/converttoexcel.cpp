#include "converttoexcel.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonParseError>
#include "parsejson.h"
#include "QDir"
#include "xlsxdocument.h"
#include "xlsxchartsheet.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"
#include "xlsxrichstring.h"
#include "xlsxworkbook.h"
using namespace QXlsx;

convertToExcel::convertToExcel()
{
    // Init variables here
    QDir currentDir = QDir::current();
    QString sCurrentPath = currentDir.absolutePath();
    QString sFilePath = sCurrentPath + "/" + "information_AE.json";
    jsonFile.setFileName(sFilePath);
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
    float _dWorkdays = 0;
    uint16_t _u16TJM = 0;

    QXlsx::Document excel;
    uint16_t _u16Row = 1;
    uint16_t _u16Col = 1;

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
        excel.write(_u16Row, _u16Col, KEY_ANNEE);
        excel.write(_u16Row, (_u16Col + 1), "-");
        excel.write(_u16Row, (_u16Col + 2), "-");
        excel.write(_u16Row, (_u16Col + 3), _u16Year);

        // Increment the number line for next iteration
        _u16Row += 2;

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
            if (!monthObj.contains(KEY_MONTH) || !monthObj.contains(KEY_TJM) || !monthObj.contains(KEY_WORKDAYS))
            {
                continue;
            }

            _sMonth = monthObj[KEY_MONTH].toString();
            _u16TJM = monthObj[KEY_TJM].toInt();
            _dWorkdays = monthObj[KEY_WORKDAYS].toDouble();

            // Write data into the xlsx file
            excel.write(_u16Row, _u16Col, KEY_MOIS);
            excel.write(_u16Row, (_u16Col + 1), _sMonth);
            _u16Row ++;
            excel.write(_u16Row, _u16Col, KEY_TJM);
            excel.write(_u16Row, (_u16Col + 1), _u16TJM);
            _u16Row ++;
            excel.write(_u16Row, _u16Col, KEY_JOURTRAVAILLES);
            excel.write(_u16Row, (_u16Col + 1), _dWorkdays);

            // Increment the number line for next iteration
            _u16Row += 2;
        }
    }

    // Create the path for the output file
    QDir currentDir = QDir::current();
    QString sCurrentPath = currentDir.absolutePath();
    QString sFilePath = sCurrentPath + "/" + "information_AE.xlsx";
    excel.saveAs(sFilePath);
    _bResult = true;

    return _bResult;
}
