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

#define PYTHON "python"
#define VARIABLE1_TO_SET "VAR1"
#define VARIABLE2_TO_SET "VAR2"
#define VARIABLE3_TO_SET "VAR3"
#define VARIABLE4_TO_SET "VAR4"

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

uint8_t Driver_Word::convert(uint16_t _u16TJM, uint8_t _u8WorkDays, uint16_t _u16TotalPrice, QString * _sOutputPath)
{
    uint8_t _u8Result = E_ERROR_NO;

    // Update folder paths
    sOutputFolderPath = MD_User_Infos::loadFolderPath();

#ifndef QT_DEBUG
    QString _sSourceFilePath = QDir::current().absolutePath() + "\\" + "billing_template.docx";
    QString _sPythonScript = QDir::current().absolutePath() + "\\" + "convertWord.py";
    _sSourceFilePath.replace("/", "\\");
    _sPythonScript.replace("/", "\\");
#else
    QString _sSourceFilePath = "F:/Code/helpAE_APP/helpAE/Utils/billing_template.docx";
    QString _sPythonScript = "F:/Code/helpAE_APP/helpAE/Utils/convertWord.py";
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
