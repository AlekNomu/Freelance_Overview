#include "driver_word.h"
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
#include "Modeldatas/md_user_infos.h"
#include "Modeldatas/md_bill.h"
#include "Utils/text_utils.h"

#define PYTHON "python"
#define VARIABLE1_TO_SET "VAR1"
#define VARIABLE2_TO_SET "VAR2"
#define VARIABLE3_TO_SET "VAR3"
#define VARIABLE4_TO_SET "VAR4"
#define VARIABLE5_TO_SET "VAR5"
#define VARIABLE6_TO_SET "VAR6"
#define VARIABLE7_TO_SET "VAR7"

#define BILL_MONTH_YEAR (0)
#define BILL_NUMBER (1)

Driver_Word::Driver_Word()
{
    sOutputFolderPath = NULL;
    u16TJM = 0;
    u8WorkDays = 0;
    u16TotalPrice = 0;

    // Init variables here
    QString sFilePath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/" + "information_AE.json";
    jsonFile.setFileName(sFilePath);
}

Driver_Word::~Driver_Word()
{

}

uint8_t Driver_Word::convert(uint16_t _u16TJM, uint8_t _u8WorkDays, uint16_t _u16TotalPrice, bool _bTVA, QString _sBillTermDate, QString * _sOutputPath)
{
    uint8_t _u8Result = E_ERROR_NO;
    uint8_t _u8BillChoice = 0;
    uint32_t _u32BillNumber = 0;
    QVariant _vValue;
    QString _sSourceFilePath;
    double _dTotalPriceTva = _u16TotalPrice * 1.2;
    double _dTVAPrice = _u16TotalPrice * 0.2;

    // Update folder paths
    sOutputFolderPath = MD_User_Infos::loadFolderPath();

#ifndef QT_DEBUG
    QString _sSourceFilePath = QDir::current().absolutePath() + "\\" + "billing_template.docx";
    QString _sPythonScript = QDir::current().absolutePath() + "\\" + "convertWord.py";
    _sSourceFilePath.replace("/", "\\");
    _sPythonScript.replace("/", "\\");
#else
    QString _sPythonScript = "F:/Code/helpAE_APP/helpAE/Utils/convertWord.py";
#endif
    QString _sFileNameBilling;
    QString _sDestinationFilePath;
    _sDestinationFilePath.replace("/", "\\");
    QString _sCmdPath = QStandardPaths::findExecutable("cmd");
    QProcess _vProcess;
    QStringList _asArguments;

    // Take the good file according to TVA status
    if(_bTVA)
    {
        _sSourceFilePath = QDir::current().absolutePath() + "\\" + "billing_tva_template.docx";
    }
    else
    {
        _sSourceFilePath = QDir::current().absolutePath() + "\\" + "billing_template.docx";
    }

    if(MD_Bill::loadBillData(TEXT_BILL_NAME, _vValue) && _vValue.canConvert<uint8_t>()) {
        _u8BillChoice = _vValue.value<uint8_t>();
    }

    // According to the user choice, set the bill name
    if(_u8BillChoice == BILL_MONTH_YEAR)
    {
        _sFileNameBilling = QString::number(QDate::currentDate().month()) + "_" + QString::number(QDate::currentDate().year());
    }
    else
    {
        if(MD_Bill::loadBillData(TEXT_NUMBER, _vValue) && _vValue.canConvert<uint32_t>()) {
            _u32BillNumber = _vValue.value<uint32_t>();
        }

        _u32BillNumber++;
        _sFileNameBilling = QString::number(_u32BillNumber);

        MD_Bill::saveBillData(TEXT_NUMBER, _u32BillNumber);
    }

    _sDestinationFilePath = sOutputFolderPath + "\\" + "Facture_" + _sFileNameBilling + ".docx";

    *_sOutputPath = _sDestinationFilePath;

    // Open the excel file
    if (QFile::exists(_sDestinationFilePath))
    {
        _u8Result = E_ERROR_FILE_EXIST;
        return _u8Result;
    }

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
              << VARIABLE5_TO_SET
              << _sBillTermDate
              << VARIABLE6_TO_SET
              << QString::number(_dTVAPrice)
              << VARIABLE7_TO_SET
              << QString::number(_dTotalPriceTva)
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
