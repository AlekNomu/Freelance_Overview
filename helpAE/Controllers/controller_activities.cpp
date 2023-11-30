#include "controller_activities.h"
#include <QDateTime>
#include <QMessageBox>
#include "Utils/text_utils.h"
#include "Utils/common.h"
#include <QStandardItemModel>
#include <QDesktopServices>
#include "Modeldatas/md_user_infos.h"

/****** Defines *******/
#define MIN_YEAR (2020)
#define MAX_DAYS_IN_MONTH (31)
#define MIN_DAYS_IN_MONTH (0)
#define MAX_TJM (2000)
#define MORNING_COLUMN (1)
#define AFTERNOON_COLUMN (2)

Controller_Activities::Controller_Activities()
{
    memset(&sUserBillData, 0, sizeof(sUserBillData));
}

Controller_Activities::~Controller_Activities()
{

}

void Controller_Activities::init(Ui::MainWindow * _pUI)
{
    pUI = _pUI;

    oDrvSQL.init();

    // Init combobox text for months
    for(uint8_t _u8I = 0; _u8I < NB_MONTH_IN_YEAR; _u8I++)
    {
        pUI->monthActivity_comboBox->addItem(asMonth[_u8I]);
    }

    // Init combobox text for years
    for(uint8_t _u8I = 0; _u8I < YEAR_TO_SHOW; _u8I++)
    {
        pUI->yearActicity_comboBox->addItem(QString::number(QDate::currentDate().year() - 1 + _u8I));
    }

    pUI->yearActicity_comboBox->setCurrentIndex(1);

    /* ---------------- TVA init ------------------------- */
    QVariant vValue;
    // Load all datas to set it in database
    if(MD_User_Infos::loadUserData(TEXT_TVA, vValue) && vValue.canConvert<bool>()) {
        sUserBillData.bIsTVA = vValue.value<bool>();
    }

    // According to the value saved, set a state on the checkbox
    if(sUserBillData.bIsTVA)
    {
        pUI->checkBox_TVA->setCheckState(Qt::Checked);
    }
    else
    {
        pUI->checkBox_TVA->setCheckState(Qt::Unchecked);
    }
    /* ---------------- End of TVA init ------------------------- */

    /* -------- Init of the excel msg box -------------- */
    msgBoxExcel.setWindowTitle(TEXT_SUCCESS);
    msgBoxExcel.setText(TEXT_OPEN_FILE);

    // Add 2 buttons for Excel popup
    btnOptionOpenExcel = msgBoxExcel.addButton(TEXT_YES, QMessageBox::YesRole);
    btnOptionNoExcel = msgBoxExcel.addButton(TEXT_NO, QMessageBox::NoRole);
    /* -------- End of init of the excel msg box -------------- */

    pUI->tableView->resize(pUI->tableView->horizontalHeader()->length(), pUI->tableView->verticalHeader()->length());

    // Init months, current month - 1 because our array starts at 0
    sUserBillData.u8Month = QDate::currentDate().month() - 1;
    pUI->monthActivity_comboBox->setCurrentIndex(sUserBillData.u8Month);
    // init years
    sUserBillData.u16Year = (uint16_t)pUI->yearActicity_comboBox->currentText().toInt();

    // Init the listview with all the days of the current month
    setTableView(sUserBillData.u16Year, sUserBillData.u8Month);
}

void Controller_Activities::addBilling(void)
{
    bool _bResult = false;

    // Check if the CA is above 39k1€ to activate TVA in database
    if((oDrvSQL.getTotalCAForYear(sUserBillData.u16Year) + sUserBillData.u32TotalMonth) >= CA_MAX_BEFORE_TVA && !sUserBillData.bIsTVA)
    {
        _bResult = true;
    }
    // If your C.A. of last year was above 36800 -> you need to enable the TVA.
    else if(oDrvSQL.getTotalCAForYear(sUserBillData.u16Year - 1) >= CA_MAX_TVA_YEAR_N1 && !sUserBillData.bIsTVA)
    {
        _bResult = true;
    }

    // Set a popup to ask the user to enable TVA
    if(_bResult)
    {
        QMessageBox::StandardButton _qResult;

        // Prepare the popup
        _qResult = QMessageBox::question(
            nullptr,
            TEXT_CONFIRM,
            TEXT_CONFIRM_TVA,
            QMessageBox::Yes | QMessageBox::No
            );

        // If user press yes, check the TVA box and save the new value
        if (_qResult == QMessageBox::Yes)
        {
            sUserBillData.bIsTVA = true;
            pUI->checkBox_TVA->setCheckState(Qt::Checked);
        }
        else
        {
            sUserBillData.bIsTVA = false;
            pUI->checkBox_TVA->setCheckState(Qt::Unchecked);
        }

        // Save the new value
        MD_User_Infos::saveUserData(TEXT_TVA, sUserBillData.bIsTVA);
    }

    if(verifyData())
    {
        oDrvSQL.addBill(sUserBillData);
    }
    else
    {
        // Don't go to next parts because the data are wrong.
        QMessageBox::warning(this, TEXT_WRONG_DATA, TEXT_WRONG_DATA_LONG);
        return;
    }
}

void Controller_Activities::deleteBilling(void)
{
    QMessageBox::StandardButton _qResult;

    // Prepare the popup
    _qResult = QMessageBox::question(
        nullptr,
        TEXT_CONFIRM,
        "Êtes-vous sûr de supprimer " + asMonth[sUserBillData.u8Month] + " " + QString::number(sUserBillData.u16Year) + " ?",
        QMessageBox::Yes | QMessageBox::No
        );

    // If user press yes, delete the month in DB
    if (_qResult == QMessageBox::Yes)
    {
        // Verify if it exists and delete it
        if(!oDrvSQL.deleteBill(sUserBillData.u16Year, sUserBillData.u8Month))
        {
            QMessageBox::critical(this, TEXT_ERROR, TEXT_NO_DATA_FOR_MONTH);
        }
    }
}

void Controller_Activities::generateExcel(void)
{
    // Verify is the data exists before
    if(!oDrvExcel.convert())
    {
        QMessageBox::critical(this, TEXT_ERROR, TEXT_NO_DATA_SET);
    }
    else
    { // If it exists, propose the user to open the excel file
        // Open the msgBox and wait an answer
        msgBoxExcel.exec();

        // Check which button is clicked
        if (msgBoxExcel.clickedButton() == btnOptionOpenExcel)
        {
            // Update the path
            sFolderPath = MD_User_Infos::loadFolderPath();
            sFilePathExcel = sFolderPath + "/" + "information_AE.xlsx";

            // Open the excel file
            if (QFile::exists(sFilePathExcel))
            {
                QDesktopServices::openUrl(QUrl::fromLocalFile(sFilePathExcel));
            }
            else
            {
                QMessageBox::critical(this, TEXT_ERROR, TEXT_FILE_DONT_EXIST);
            }
        }
    }
}

void Controller_Activities::clearDaysSelection(void)
{
    // Reset values when the user reset the selection
    sUserBillData.dWorkDays = 0;
    sUserBillData.dDaysListMorning = 0;
    sUserBillData.dDaysListAfternoon = 0;

    pUI->tableView->clearSelection();
}

void Controller_Activities::updateYear(void)
{
    sUserBillData.u16Year = (uint16_t)pUI->yearActicity_comboBox->currentText().toInt();

    // check the min year before that
    if(sUserBillData.u16Year >= MIN_YEAR)
    {
        // Set the list view when the year change
        setTableView(sUserBillData.u16Year, sUserBillData.u8Month);
    }
}

void Controller_Activities::updateMonth(uint8_t _u8Index)
{
    sUserBillData.u8Month = _u8Index;

    // Set the list view when the year change
    setTableView(sUserBillData.u16Year, sUserBillData.u8Month);
}

void Controller_Activities::selectWorkableDays(void)
{
    pUI->tableView->clearSelection();

    // Get number of days in the month
    QDate _qDate(sUserBillData.u16Year, (sUserBillData.u8Month + 1), FIRST_DAY_IN_MONTH);
    int daysInMonth = _qDate.daysInMonth();

    // For every days in the month
    for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= daysInMonth; _u8Day++)
    {
        // Get the current day and the day of the week
        QDate currentDate(sUserBillData.u16Year, (sUserBillData.u8Month + 1), _u8Day);
        int dayOfWeek = currentDate.dayOfWeek();

        // If the day is between monday and friday, select it
        if(dayOfWeek < WEEK_END_DAY)
        {
            pUI->tableView->setCurrentIndex(pUI->tableView->model()->index((_u8Day - 1), 1));
            pUI->tableView->setCurrentIndex(pUI->tableView->model()->index((_u8Day - 1), 2));
        }
    }
}

void Controller_Activities::updateTVA(bool _bValue)
{
    sUserBillData.bIsTVA = _bValue;
    // Save the new value
    MD_User_Infos::saveUserData(TEXT_TVA, sUserBillData.bIsTVA);
}

/************ Private functions ******************/
bool Controller_Activities::verifyData(void)
{
    bool _bResult = true;
    QVariant vValue;

    // Get the tableView data for later uses
    getTableData();

    // Load all datas to set it in database
    if(MD_User_Infos::loadUserData(KEY_TJM, vValue) && vValue.canConvert<uint16_t>()) {
        sUserBillData.u16TJM = vValue.value<uint16_t>();
    }
    if(MD_User_Infos::loadUserData(TEXT_URSAFF, vValue) && vValue.canConvert<double>()) {
        sUserBillData.dUrsaff = vValue.value<double>();
    }
    if(MD_User_Infos::loadUserData(TEXT_VL, vValue) && vValue.canConvert<double>()) {
        sUserBillData.dVl = vValue.value<double>();
    }
    if(MD_User_Infos::loadUserData(TEXT_TAXES, vValue) && vValue.canConvert<double>()) {
        sUserBillData.dTaxeRate = vValue.value<double>();
    }
    if(MD_User_Infos::loadUserData(TEXT_COSTS, vValue) && vValue.canConvert<uint16_t>()) {
        sUserBillData.u16Costs = vValue.value<uint16_t>();
    }
    if(MD_User_Infos::loadUserData(TEXT_MAX_CA, vValue) && vValue.canConvert<uint32_t>()) {
        sUserBillData.u32MaxAE = vValue.value<uint32_t>();
    }

    // Calculate the total of money for a month
    sUserBillData.u32TotalMonth = sUserBillData.u16TJM * sUserBillData.dWorkDays;

    // Check the year
    if(sUserBillData.u16Year <= MIN_YEAR)
    {
        _bResult = false;
    }
    else if(sUserBillData.u16Year > (QDate::currentDate().year() + YEAR_TO_SHOW))
    {
        _bResult = false;
    }

    // Check the month
    if(sUserBillData.u8Month >= NB_MONTH_IN_YEAR)
    {
        _bResult = false;
    }

    // Check number of work days
    if(sUserBillData.dWorkDays > MAX_DAYS_IN_MONTH)
    {
        _bResult = false;
    }
    else if(sUserBillData.dWorkDays <= MIN_DAYS_IN_MONTH)
    {
        _bResult = false;
    }

    if(sUserBillData.u16TJM > MAX_TJM)
    {
        _bResult = false;
    }

    return _bResult;
}

void Controller_Activities::setTableView(uint16_t _u16Year, uint8_t _u8Month)
{
    QStandardItemModel * _qModel = new QStandardItemModel(pUI->tableView);
    QDate _qDate(_u16Year, (_u8Month + 1), FIRST_DAY_IN_MONTH);
    uint8_t _u8DaysInMonth = _qDate.daysInMonth();

    _qModel->setColumnCount(3);
    pUI->tableView->setModel(_qModel);

    // For every days in the month
    for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= _u8DaysInMonth; _u8Day++)
    {
        // Get the current day and the day of the week
        QDate currentDate(_u16Year, (_u8Month + 1), _u8Day);
        uint8_t _u8DayOfWeek = currentDate.dayOfWeek();

        // Get the day name and uppercase on the first case
        QString _sDayName = QLocale(QLocale::system()).dayName(_u8DayOfWeek, QLocale::LongFormat);
        QString _sCapitalizedDayName = _sDayName.left(1).toUpper() + _sDayName.mid(1);

        // Add the items to the list
        QStandardItem * _qItem1 = new QStandardItem(QString("%1 %2").arg(_sCapitalizedDayName, QString::number(_u8Day)));
        QStandardItem * _qItem2 = new QStandardItem(TEXT_MORNING);
        QStandardItem * _qItem3 = new QStandardItem(TEXT_AFTERNOON);

        // Disable the selection on the first row
        _qItem1->setFlags(_qItem1->flags() & ~Qt::ItemIsSelectable);

        // Set each item to its corresponding row and column using setItem()
        _qModel->setItem(_u8Day - FIRST_DAY_IN_MONTH, 0, _qItem1); // column 0
        _qModel->setItem(_u8Day - FIRST_DAY_IN_MONTH, 1, _qItem2); // column 1
        _qModel->setItem(_u8Day - FIRST_DAY_IN_MONTH, 2, _qItem3); // column 2
    }

    // Resize columns to fit the contents
    pUI->tableView->resizeColumnsToContents();
}

void Controller_Activities::getTableData(void)
{
    uint64_t _u64DaysListMorning = 0;
    uint64_t _u64DaysListAfternoon = 0;

    // Reset the days list before we set it again
    sUserBillData.dDaysListMorning = 0;
    sUserBillData.dDaysListAfternoon = 0;
    sUserBillData.dWorkDays = 0;

    // Get all the selected indexes
    qSelectedIndexes = pUI->tableView->selectionModel()->selectedIndexes();

    // Set the days list for every elements selected and add a work day
    foreach (QModelIndex _qIndex, qSelectedIndexes)
    {
        // For the morning column, check the days selected
        if (_qIndex.column() == MORNING_COLUMN)
        {
            _u64DaysListMorning |= 1 << (_qIndex.row());
            // Add half day for every iteration
            sUserBillData.dWorkDays += 0.5;
        }
        // For the afternoon column, check the days selected
        else if (_qIndex.column() == AFTERNOON_COLUMN)
        {
            _u64DaysListAfternoon |= 1 << (_qIndex.row());
            // Add half day for every iteration
            sUserBillData.dWorkDays += 0.5;
        }
    }

    // Copy data into the double variable
    sUserBillData.dDaysListMorning = _u64DaysListMorning;
    sUserBillData.dDaysListAfternoon = _u64DaysListAfternoon;
}
