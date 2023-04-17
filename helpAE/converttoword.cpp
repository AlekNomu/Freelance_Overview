#include "converttoword.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonParseError>
#include "parsejson.h"
#include "QDir"
#include <QCoreApplication>
#include <QProcess>

convertToWord::convertToWord()
{
    u16TJM = 0;
    u8WorkDays = 0;

    // Init variables here
    QString sFilePath = QDir::current().absolutePath() + "/" + "information_AE.json";
    jsonFile.setFileName(sFilePath);
}

convertToWord::~convertToWord()
{

}

uint8_t convertToWord::getDataFromJson(uint16_t _u16Year, QString sMonth)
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
            requestedMonthObj.contains(KEY_WORKDAYS) && requestedMonthObj[KEY_WORKDAYS].isDouble())
        {
            // Data to use from the JSON
            u16TJM = requestedMonthObj[KEY_TJM].toInt();
            u8WorkDays = requestedMonthObj[KEY_WORKDAYS].toInt();

            // Use the data from the JSON
            convert(u16TJM, u8WorkDays);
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

bool convertToWord::convert(uint16_t _u16TJM, uint8_t _u8WorkDays)
{
    bool _bResult = false;
    QString sourceFilePath = "F:/Code/helpAE_APP/helpAE/billing_template.docx";
    QString destinationFilePath = QDir::current().absolutePath() + "/" + "billing1.docx";
    QString pythonScript = "F:/Code/helpAE_APP/helpAE/convertWord.py";
    QProcess process;
    QStringList arguments;

    arguments << pythonScript
              << sourceFilePath
              << "VAR1"
              << "zozolil"//QString::number(_u16TJM)
              << "VAR2"
              << "cocolal"//QString::number(_u8WorkDays)
              << destinationFilePath;

    // Définir la commande d'exécution du processus // C:\Users\Alek\AppData\Local\Programs\Python\Python311\python.exe
    process.start("python", arguments);

    // Attendre que le processus se termine
    process.waitForBytesWritten(-1);

    if (process.error() != QProcess::UnknownError) {
            qDebug() << "Erreur lors de l'exécution du processus : " << process.errorString();
            // Gérer l'erreur ici
        } else {
            // Attendre que le processus se termine
            process.waitForFinished(-1);
            // Récupérer la sortie standard et d'erreur du processus (si nécessaire)
            QString output = process.readAllStandardOutput();
            QString error = process.readAllStandardError();

            qDebug() << "toto" << output << error;
        }

    return _bResult;
}
