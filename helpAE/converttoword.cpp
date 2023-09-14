#include "converttoword.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonParseError>
#include "QDir"
#include <QStandardPaths>
#include <QCoreApplication>
#include <QProcess>
#include <QLocale>
#include "text_utils.h"

#define PYTHON "python"
#define VARIABLE1_TO_SET "VAR1"
#define VARIABLE2_TO_SET "VAR2"
#define VARIABLE3_TO_SET "VAR3"
#define VARIABLE4_TO_SET "VAR4"

convertToWord::convertToWord()
{
    sOutputFolderPath = NULL;
    u16TJM = 0;
    u8WorkDays = 0;
    u16TotalPrice = 0;

    // Init variables here
    QString sFilePath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/" + "information_AE.json";
    jsonFile.setFileName(sFilePath);
}

convertToWord::~convertToWord()
{

}

uint8_t convertToWord::getDataFromJson(uint16_t _u16Year, QString sMonth, QString * _sOutputPath)
{
    QByteArray jsonData;
    QJsonDocument jsonDoc;
    QJsonObject jsonObj;
    QJsonObject yearObj;
    QJsonObject requestedYearObj;
    QJsonArray yearsArray;
    QJsonObject monthObj;
    QJsonObject requestedMonthObj;
    QJsonArray monthsArray;
    uint8_t _u8ErrorConvert = E_ERROR_NO;

    // If the file can't be open, return error
    if (!jsonFile.open(QIODevice::ReadOnly))
    {
        return E_ERROR_JSON_WRONG;
    }

    jsonData = jsonFile.readAll();
    jsonFile.close();
    jsonDoc = QJsonDocument::fromJson(jsonData);

    // If the file has no object -> return error
    if (!jsonDoc.isObject())
    {
        return E_ERROR_JSON_WRONG;
    }

    jsonObj = jsonDoc.object();

    // If years does not exist and/or is not an array
    if (!jsonObj.contains(KEY_YEARS) || !jsonObj[KEY_YEARS].isArray())
    {
        return E_ERROR_JSON_WRONG;
    }

    // Search for the year asked by the user
    yearsArray = jsonObj[KEY_YEARS].toArray();

    foreach (const QJsonValue &yearValue, yearsArray)
    {
        yearObj = yearValue.toObject();
        uint16_t _u16YearToCheck = yearObj[KEY_YEAR].toInt();

        // Year has been found into the JSON
        if (_u16YearToCheck == _u16Year)
        {
            requestedYearObj = yearObj;
            break;
        }
    }

    // If the year is not empty
    if (!requestedYearObj.isEmpty())
    {
        // Search for the month asked by the user
        monthsArray = requestedYearObj[KEY_MONTHS].toArray();
        foreach (const QJsonValue &monthValue, monthsArray)
        {
            monthObj = monthValue.toObject();
            QString _sMonthToCheck = monthObj[KEY_MONTH].toString();

            // Month has been found into the JSON
            if (_sMonthToCheck.compare(sMonth, Qt::CaseInsensitive) == 0)
            {
                requestedMonthObj = monthObj;
                break;
            }
        }
    }
    else
    { // Year not found
        return E_ERROR_NO_YEAR;
    }

    // If the data is not empty
    if (!requestedMonthObj.isEmpty())
    {
        if (requestedMonthObj.contains(KEY_TJM) && requestedMonthObj[KEY_TJM].isDouble() &&
            requestedMonthObj.contains(KEY_WORKDAYS) && requestedMonthObj[KEY_WORKDAYS].isDouble() &&
            requestedMonthObj.contains(KEY_TOTAL) && requestedMonthObj[KEY_TOTAL].isDouble())
        {
            // Data to use from the JSON
            u16TJM = requestedMonthObj[KEY_TJM].toInt();
            u8WorkDays = requestedMonthObj[KEY_WORKDAYS].toDouble();
            u16TotalPrice = requestedMonthObj[KEY_TOTAL].toInt();

            // Use the data from the JSON
            _u8ErrorConvert = convert(u16TJM, u8WorkDays, u16TotalPrice, _sOutputPath);

            // If there is an error return it
            if(_u8ErrorConvert != E_ERROR_NO) {
                return _u8ErrorConvert;
            }
        }
        else
        { // No TJM & work days data
            return E_ERROR_NO_DATA;
        }
    }
    else
    { // Month not found
        return E_ERROR_NO_MONTH;
    }

    return E_ERROR_NO;
}

uint8_t convertToWord::convert(uint16_t _u16TJM, uint8_t _u8WorkDays, uint16_t _u16TotalPrice, QString * _sOutputPath)
{
    uint8_t _u8Result = E_ERROR_NO;

#ifndef QT_DEBUG
    QString _sSourceFilePath = QDir::current().absolutePath() + "\\" + "billing_template.docx";
    QString _sPythonScript = QDir::current().absolutePath() + "\\" + "convertWord.py";
    _sSourceFilePath.replace("/", "\\");
    _sPythonScript.replace("/", "\\");
#else
    QString _sSourceFilePath = "F:/Code/helpAE_APP/helpAE/billing_template.docx";
    QString _sPythonScript = "F:/Code/helpAE_APP/helpAE/convertWord.py";
#endif
    QString _sFileNameBilling = "Facture-" + QString::number(QDate::currentDate().day()) + "_" + QString::number(QDate::currentDate().month()) + "_" +
    QString::number(QDate::currentDate().year());
    QString _sDestinationFilePath = sOutputFolderPath + "\\" + _sFileNameBilling + ".docx";
    _sDestinationFilePath.replace("/", "\\");
    QString _sCmdPath = QStandardPaths::findExecutable("cmd");
    QProcess _vProcess;
    QStringList _asArguments;

    *_sOutputPath = _sDestinationFilePath;

    // Initialize arguments with values
    _asArguments << "/C"
              << PYTHON
              <<_sPythonScript
              << _sSourceFilePath
              << VARIABLE1_TO_SET
              << _sFileNameBilling
              << VARIABLE2_TO_SET
              << QString::number(_u8WorkDays)
              << VARIABLE3_TO_SET
              << QString::number(_u16TJM)
              << VARIABLE4_TO_SET
              << QString::number(_u16TotalPrice)
              << _sDestinationFilePath;

    // Define the process to start in python
    _vProcess.start(_sCmdPath, _asArguments);

    // Wait until it is started
    if(_vProcess.waitForStarted())
    {
        if (_vProcess.error() != QProcess::UnknownError)
        {
            qDebug() << "Error during the process : " << _vProcess.errorString();
            _u8Result = E_ERROR_PYTHON_NO_PATH;
        }
        else
        {
            // Wait the end of the python script
            _vProcess.waitForFinished(-1);
        }
    }

    return _u8Result;
}

void convertToWord::setOutputPath(QString _sOutputPath)
{
    sOutputFolderPath = _sOutputPath;
}
