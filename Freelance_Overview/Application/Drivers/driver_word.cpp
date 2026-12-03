#include "driver_word.h"
#include "QDir"
#include <QStandardPaths>
#include <QCoreApplication>
#include <QLocale>
#include "mgt_modeldata.hpp"
#include "billing_calc.h"

/****** Constants *******/
constexpr const char * PYTHON = "python";
// Placeholders replaced in the Word template
constexpr const char * VARIABLE1_TO_SET = "VAR1";
constexpr const char * VARIABLE2_TO_SET = "VAR2";
constexpr const char * VARIABLE3_TO_SET = "VAR3";
constexpr const char * VARIABLE4_TO_SET = "VAR4";
constexpr const char * VARIABLE5_TO_SET = "VAR5";
constexpr const char * VARIABLE6_TO_SET = "VAR6";
constexpr const char * VARIABLE7_TO_SET = "VAR7";
constexpr int WAIT_FOREVER = -1; /**< QProcess::waitForFinished() without timeout */

Driver_Word::Driver_Word()
{
    sOutputFolderPath = NULL;
}

Driver_Word::~Driver_Word()
{

}

uint8_t Driver_Word::convert(sBillData sUserBillData, QString * _sOutputPath)
{
    uint8_t _u8Result = E_ERROR_NO;
    uint8_t _u8BillChoice = 0;
    uint32_t _u32BillNumber = 0;
    QString _sSourceFilePath;
    const BillingCalc::VatAmounts _sVat = BillingCalc::vatOn(sUserBillData.u32TotalMonth);
    double _dTotalPriceTva = _sVat.totalWithVat;
    double _dTVAPrice = _sVat.vat;

    // Update folder path
    GET_MD_QSTRING(MODELDATA_USER_INFOS, E_MD_ATTR_USER_INFOS_FOLDER_PATH, &sOutputFolderPath);

    // Templates and script are copied next to the executable (by the build and by the installer)
    const QDir _qAppDir(QCoreApplication::applicationDirPath());

    // Take the good file according to TVA status
    if(sUserBillData.bIsTVA)
    {
        _sSourceFilePath = QDir::toNativeSeparators(_qAppDir.filePath("billing_tva_template.docx"));
    }
    else
    {
        _sSourceFilePath = QDir::toNativeSeparators(_qAppDir.filePath("billing_template.docx"));
    }

    QString _sPythonScript = QDir::toNativeSeparators(_qAppDir.filePath("convertWord.py"));
    QString _sFileNameBilling;
    QString _sDestinationFilePath;
    _sDestinationFilePath.replace("/", "\\");
    QString _sCmdPath = QStandardPaths::findExecutable("cmd");
    QStringList _asArguments;

    GET_MD(MODELDATA_BILL, E_MD_ATTR_BILL_NAME, &_u8BillChoice);

    // According to the user choice, set the bill name
    if(_u8BillChoice == BILL_NAME_MONTH_YEAR)
    {
        _sFileNameBilling = QString::number(sUserBillData.u8Month) + "_" + QString::number(sUserBillData.u16Year);
    }
    else
    {
        GET_MD(MODELDATA_BILL, E_MD_ATTR_BILL_NUMBER, &_u32BillNumber);

        _sFileNameBilling = QString::number(_u32BillNumber);
        _u32BillNumber++;

        SET_MD(MODELDATA_BILL, E_MD_ATTR_BILL_NUMBER, _u32BillNumber);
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
              << QString::number(sUserBillData.dWorkDays)
              << VARIABLE3_TO_SET
              << QString::number(sUserBillData.u16TJM)
              << VARIABLE4_TO_SET
              << QString::number(sUserBillData.u32TotalMonth)
              << VARIABLE5_TO_SET
              << sUserBillData.sBillTerm
              << VARIABLE6_TO_SET
              << QString::number(_dTVAPrice)
              << VARIABLE7_TO_SET
              << QString::number(_dTotalPriceTva)
              << _sDestinationFilePath;

    // Define the process to start in python
    vProcess.start(_sCmdPath, _asArguments);

    return _u8Result;
}

uint8_t Driver_Word::waitForFinished(void)
{
    uint8_t _u8Result = E_ERROR_NO;

    // Wait until it is started
    if(vProcess.waitForStarted())
    {
        if (vProcess.error() != QProcess::UnknownError)
        {
            qDebug() << "Error during the process : " << vProcess.errorString();
            _u8Result = E_ERROR_PYTHON_NO_PATH;
        }
        else
        {
            // Wait the end of the python script
            vProcess.waitForFinished(WAIT_FOREVER);
        }
    }

    return _u8Result;
}
