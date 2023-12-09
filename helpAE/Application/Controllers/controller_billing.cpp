#include "controller_billing.h"
#include <QMessageBox>
#include <QDesktopServices>
#include "text_utils.h"
#include "common.h"
#include "driver_sql.h"
#include <QProgressBar>
/****** Defines *******/

Controller_Billing::Controller_Billing(QWidget *parent) : QMainWindow(parent)
{
    u8BillName = BILL_NAME_MONTH_YEAR;
    u32BillNumber = DEFAULT_BILL_NUMBER;
}

Controller_Billing::~Controller_Billing()
{

}

void Controller_Billing::init(Ui::MainWindow * _pUI, MD_Bill * _poMdBill)
{
    pUI = _pUI;
    poMDBill = _poMdBill;

    // Init combobox text for months
    for(uint8_t _u8I = 1; _u8I <= NB_MONTH_IN_YEAR; _u8I++)
    {
        pUI->comboBoxPDF->addItem(asMonth[(_u8I - 1)]);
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

    poMDBill->getValue(E_MD_ATTR_BILL_NAME, &u8BillName);

    // Set visible according to user choice
    if(u8BillName == BILL_NAME_MONTH_YEAR)
    {
        pUI->billName_label->setVisible(false);
        pUI->billName_lineEdit->setVisible(false);
    }
    else
    { // If visible, set the number of the bill into the line edit
        poMDBill->getValue(E_MD_ATTR_BILL_NUMBER, &u32BillNumber);
        pUI->billName_lineEdit->setText(QString::number(u32BillNumber));
    }
}

void Controller_Billing::generateBill(void)
{
    sBillData sUserBillData;
    uint8_t _u8ErrorConvert = 0;
    QString _sOutputFilePath; // Output pdf path

    memset(&sUserBillData, 0, sizeof(sUserBillData));

    sUserBillData = Driver_SQL::getBillFromGivenDate(pUI->comboBoxYearPDF->currentText().toInt(), (pUI->comboBoxPDF->currentIndex() + 1));

    // This month is empty, tell the user
    if(sUserBillData.u32TotalMonth == 0)
    {
        QMessageBox::critical(this, TEXT_ERROR, TEXT_NO_DATA_FOR_MONTH);
        return;
    }

    poMDBill->getValue(E_MD_ATTR_BILL_NAME, &u8BillName);

    // If the user has changed the bill number, take it for his bill
    if(u8BillName == BILL_NAME_NUMBER)
    {
        u32BillNumber = pUI->billName_lineEdit->text().toInt();
        poMDBill->setValue(E_MD_ATTR_BILL_NUMBER, u32BillNumber);
    }

    // Use the data from the DB
    _u8ErrorConvert = oDrvWord.convert(sUserBillData.u16TJM, sUserBillData.dWorkDays, sUserBillData.u32TotalMonth, sUserBillData.bIsTVA, sUserBillData.sBillTerm, &_sOutputFilePath);

    // Catch the potential error
    if(_u8ErrorConvert == E_ERROR_FILE_EXIST)
    {
        QMessageBox::critical(this, TEXT_ERROR, TEXT_FILE_EXIST);
        return;
    }

    ManageProgressBar();
    _u8ErrorConvert = oDrvWord.waitForFinished();

    // Catch the potential error
    if(_u8ErrorConvert == E_ERROR_PYTHON_NO_PATH)
    {
        QMessageBox::critical(this, TEXT_ERROR, TEXT_NO_PYTHON);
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

        // Update the bill number after the file is generated
        poMDBill->getValue(E_MD_ATTR_BILL_NUMBER, &u32BillNumber);
        pUI->billName_lineEdit->setText(QString::number(u32BillNumber));
    }
}

/******************** Private functions *******************/
void Controller_Billing::ManageProgressBar(void)
{
    QProgressBar * _qProgressBar;

    // Set the popup size
    QDialog popup = QDialog(this);
    popup.setFixedSize(300, 100);
    popup.setWindowTitle(TEXT_LOADING);

    // progress bar range et size
    _qProgressBar = new QProgressBar(&popup);
    _qProgressBar->setRange(0, 100);
    _qProgressBar->setGeometry(30, 30, 240, 25);

    // create a timer for the progressbar
    QTimer * _qTimer = new QTimer(&popup);
    _qTimer->start(25); // start timer

    QObject::connect(_qTimer, &QTimer::timeout, [&]() {
        // Update the percent everytime we enter here
        _qProgressBar->setValue(_qProgressBar->value() + 1);

        // When the progress bar is full, stop the timer
        if (_qProgressBar->value() >= _qProgressBar->maximum())
        {
            _qTimer->stop();
            popup.close();
        }
    });

    _qProgressBar->show();
    _qProgressBar->setVisible(true);

    popup.exec();
}
