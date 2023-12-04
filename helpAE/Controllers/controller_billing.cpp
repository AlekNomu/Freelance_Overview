#include "controller_billing.h"
#include <QMessageBox>
#include <QDesktopServices>
#include "Utils/text_utils.h"
#include "Utils/common.h"
#include "Drivers/driver_sql.h"

/****** Defines *******/

Controller_Billing::Controller_Billing()
{

}

Controller_Billing::~Controller_Billing()
{

}

void Controller_Billing::init(Ui::MainWindow * _pUI)
{
    pUI = _pUI;

    // Init combobox text for months
    for(uint8_t _u8I = 0; _u8I < NB_MONTH_IN_YEAR; _u8I++)
    {
        pUI->comboBoxPDF->addItem(asMonth[_u8I]);
    }

    // Init combobox text for years
    for(uint8_t _u8I = 0; _u8I < YEAR_TO_SHOW; _u8I++)
    {
        pUI->comboBoxYearPDF->addItem(QString::number(QDate::currentDate().year() - 1 + _u8I));
    }

    // Set the first index for current year
    pUI->comboBoxYearPDF->setCurrentIndex(1);

    /* -------- Init of the PDF msg box -------------- */
    msgBoxPDF.setWindowTitle(TEXT_SUCCESS);
    msgBoxPDF.setText(TEXT_OPEN_FILE);

    // Add 2 buttons for the PDF popup
    btnOptionOpenPDF = msgBoxPDF.addButton(TEXT_YES, QMessageBox::YesRole);
    btnOptionOKPDF = msgBoxPDF.addButton(TEXT_NO, QMessageBox::NoRole);
    /* -------- End of init of the PDF msg box -------------- */

    // Initialize the current month for the combobox
    pUI->comboBoxPDF->setCurrentIndex((QDate::currentDate().month() - 1));
}

void Controller_Billing::generateBill(void)
{
    sBillData sUserBillData;
    uint8_t _u8ErrorConvert = 0;
    QString _sOutputFilePath; // Output pdf path

    memset(&sUserBillData, 0, sizeof(sUserBillData));

    sUserBillData = Driver_SQL::getBillFromGivenDate(pUI->comboBoxYearPDF->currentText().toInt(), pUI->comboBoxPDF->currentIndex());

    // This month is empty, tell the user
    if(sUserBillData.u32TotalMonth == 0)
    {
        QMessageBox::critical(this, TEXT_ERROR, TEXT_NO_DATA_FOR_MONTH);
        return;
    }

    // Use the data from the JSON
    _u8ErrorConvert = oDrvWord.convert(sUserBillData.u16TJM, sUserBillData.dWorkDays, sUserBillData.u32TotalMonth, sUserBillData.bIsTVA, sUserBillData.sBillTerm, &_sOutputFilePath);

    switch(_u8ErrorConvert)
    {
    case E_ERROR_PYTHON_NO_PATH:

        QMessageBox::critical(this, TEXT_ERROR, TEXT_NO_PYTHON);
        break;
    case E_ERROR_FILE_EXIST:
        QMessageBox::critical(this, TEXT_ERROR, TEXT_FILE_EXIST);
        break;
    default:
        break;
    }

    // Open the msgBox and wait an answer
    msgBoxPDF.exec();

    // Check which button is clicked
    if (msgBoxPDF.clickedButton() == btnOptionOpenPDF)
    {
        // Open the PDF file
        _sOutputFilePath.replace(FILE_TYPE_DOCX, FILE_TYPE_PDF);
        if (QFile::exists(_sOutputFilePath))
        {
            QDesktopServices::openUrl(QUrl::fromLocalFile(_sOutputFilePath));
        }
        else
        {
            QMessageBox::critical(this, TEXT_ERROR, TEXT_FILE_DONT_EXIST);
        }
    }
}
