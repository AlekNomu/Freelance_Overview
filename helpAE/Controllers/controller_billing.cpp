#include "controller_billing.h"
#include <QMessageBox>
#include <QDesktopServices>
#include "Utils/text_utils.h"
#include "Utils/common.h"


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
    u8Month = QDate::currentDate().month() - 1;
    pUI->comboBoxPDF->setCurrentIndex((u8Month));

    oDrvWord.setOutputPath(sFolderPath);
}

void Controller_Billing::generateBill(void)
{
    QString _sOutputFilePath; // Output pdf path

    // Call the function to do the PDF file
    switch(oDrvWord.getDataFromJson(pUI->comboBoxYearPDF->currentText().toInt(), pUI->comboBoxPDF->currentText(), &_sOutputFilePath))
    {
    case E_ERROR_NO:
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
        break;
    case E_ERROR_JSON_WRONG:
        QMessageBox::critical(this, TEXT_ERROR, TEXT_FILE_DONT_EXIST);
        break;
    case E_ERROR_NO_YEAR:
        QMessageBox::critical(this, TEXT_ERROR, TEXT_YEAR_NOT_FILLED);
        break;
    case E_ERROR_NO_MONTH:
        QMessageBox::critical(this, TEXT_ERROR, TEXT_MONTH_NOT_FILLED);
        break;
    case E_ERROR_NO_DATA:
        QMessageBox::critical(this, TEXT_ERROR, TEXT_NO_DATA_FOR_MONTH);
        break;
    case E_ERROR_PYTHON_NO_PATH:
        QMessageBox::critical(this, TEXT_ERROR, TEXT_NO_PYTHON);
        break;
    default:
        break;
    }
}
