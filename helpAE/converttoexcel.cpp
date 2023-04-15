#include "converttoexcel.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonParseError>
#include "parsejson.h"
#include "xlsxdocument.h"
#include "xlsxchartsheet.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"
#include "xlsxrichstring.h"
#include "xlsxworkbook.h"
using namespace QXlsx;

const QString sFilePath = "F:/Code/helpAE_APP/helpAE/test.json";

convertToExcel::convertToExcel()
{
    // Init variables here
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
    uint8_t _u8Workdays = 0;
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
        excel.write(_u16Row, _u16Col, "Année");
        excel.write(_u16Row, (_u16Col + 1), _u16Year);

        // Incrémenter le numéro de ligne pour écrire la prochaine ligne
        _u16Row++;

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
            _u8Workdays = monthObj[KEY_WORKDAYS].toInt();

            // Utiliser les valeurs pour générer les données de la feuille Excel
            // Vous pouvez utiliser une bibliothèque de génération Excel, comme QtXlsxWriter ou SimpleXlsxWriter, pour écrire les données dans un fichier Excel.
            excel.write(_u16Row, _u16Col, _sMonth);
            excel.write(_u16Row, (_u16Col + 1), _u16TJM);
            excel.write(_u16Row, (_u16Col + 2), _u8Workdays);

            // Incrémenter le numéro de ligne pour écrire la prochaine ligne
            _u16Row++;
        }
    }

    excel.saveAs("F:/Code/helpAE_APP/helpAE/fichier.xlsx");
    _bResult = true;

    return _bResult;
}
