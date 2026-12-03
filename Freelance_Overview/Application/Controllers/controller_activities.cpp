#include "controller_activities.h"
#include <QDateTime>
#include <QMessageBox>
#include "text_utils.h"
#include "common.h"
#include <QStandardItemModel>
#include <QDesktopServices>
#include "billing_calc.h"

/****** Constants *******/
constexpr int DAY_COLUMN = 0;             /**< Days table: day name */
constexpr int MORNING_COLUMN = 1;         /**< Days table: morning */
constexpr int AFTERNOON_COLUMN = 2;       /**< Days table: afternoon */
constexpr int NB_TABLE_COLUMNS = 3;
constexpr double HALF_DAY = 0.5;          /**< One selected cell of the days table */
constexpr int DEFAULT_DELTA_DAYS = 45;    /**< Default due date: 45 days after the end of the month */
constexpr int PREVIOUS_YEARS_SHOWN = 1;   /**< The year selector starts one year before the current year */

Controller_Activities::Controller_Activities()
{
    memset(&sUserBillData, 0, sizeof(sUserBillData));
    bStarted = false;
}

Controller_Activities::~Controller_Activities()
{

}

void Controller_Activities::init(Ui::MainWindow * _pUI, MD_User_Infos * _poMdUserInfos, MD_Bill * _poMdBill)
{
    QStringList _qslChoices = {TEXT_END_OF_NEXT_MONTH, TEXT_DATE_CHOICE};

    pUI = _pUI;
    poMDUserInfos = _poMdUserInfos;
    poMDBill = _poMdBill;

    oDrvSQL.init();

    // Init combobox text for months
    for(uint8_t _u8I = 1; _u8I <= NB_MONTH_IN_YEAR; _u8I++)
    {
        pUI->monthActivity_comboBox->addItem(asMonth[(_u8I - 1)]);
    }

    // Init combobox text for years
    for(uint8_t _u8I = 0; _u8I < YEAR_TO_SHOW; _u8I++)
    {
        pUI->yearActicity_comboBox->addItem(QString::number(QDate::currentDate().year() - PREVIOUS_YEARS_SHOWN + _u8I));
    }

    // Select the current year
    pUI->yearActicity_comboBox->setCurrentIndex(PREVIOUS_YEARS_SHOWN);

    /* ---------------- TVA init ------------------------- */
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_TVA, &sUserBillData.bIsTVA);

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

    pUI->tableView->resize(pUI->tableView->horizontalHeader()->length(), pUI->tableView->verticalHeader()->length());

    /* -------- Init of the billterm checkbox -------------- */
    pUI->BillTermChoice_comboBox->addItems(_qslChoices);
    pUI->date_BillTermEdit->setDate(QDate::currentDate());

    // Get the old value saved
    poMDBill->getValue(E_MD_ATTR_BILL_TERM_CHOICE, &u8BillTerm);
    pUI->BillTermChoice_comboBox->setCurrentIndex(u8BillTerm);

    if(u8BillTerm == BILL_TERM_MONTH)
    {
        pUI->date_BillTermEdit->setVisible(false);
    }
    else
    {
        pUI->date_BillTermEdit->setVisible(true);
        setBillTermDate(true);
    }
    /* -------- End of init of the billterm checkbox -------------- */

    // Init months, current month - 1 because our array starts at 0
    sUserBillData.u8Month = QDate::currentDate().month();
    pUI->monthActivity_comboBox->setCurrentIndex((sUserBillData.u8Month - 1));
    // init years
    sUserBillData.u16Year = (uint16_t)pUI->yearActicity_comboBox->currentText().toInt();

    // Init the listview with all the days of the current month
    setTableView(sUserBillData.u16Year, sUserBillData.u8Month);
    bStarted = true;
}

void Controller_Activities::addBilling(void)
{
    // The month is already saved: ask before replacing it
    if(Driver_SQL::getBillFromGivenDate(sUserBillData.u16Year, sUserBillData.u8Month).u16Year != 0)
    {
        QMessageBox::StandardButton _qResult = QMessageBox::question(
            nullptr,
            TEXT_CONFIRM,
            asMonth[(sUserBillData.u8Month - 1)] + " " + QString::number(sUserBillData.u16Year) + TEXT_MONTH_ALREADY_SAVED,
            QMessageBox::Yes | QMessageBox::No
            );

        if(_qResult != QMessageBox::Yes)
        {
            return;
        }
    }

    updateMonthGap();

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
        "Êtes-vous sûr de supprimer " + asMonth[(sUserBillData.u8Month - 1)] + " " + QString::number(sUserBillData.u16Year) + " ?",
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
        // Update the path
        poMDUserInfos->getQString(E_MD_ATTR_USER_INFOS_FOLDER_PATH, &sFolderPath);
        sFilePathExcel = sFolderPath + "/" + "Freelance_Overview.xlsx";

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

        // Only if the app is started
        if(bStarted)
        {
            setBillTermDate(false);
        }
    }
}

void Controller_Activities::updateMonth(uint8_t _u8Index)
{
    sUserBillData.u8Month = (_u8Index + 1);

    // Set the list view when the year change
    setTableView(sUserBillData.u16Year, sUserBillData.u8Month);

    // Only if the app is started
    if(bStarted)
    {
        setBillTermDate(false);
    }
}

void Controller_Activities::selectWorkableDays(void)
{
    pUI->tableView->clearSelection();

    // Get number of days in the month
    QDate _qDate(sUserBillData.u16Year, sUserBillData.u8Month, FIRST_DAY_IN_MONTH);
    int daysInMonth = _qDate.daysInMonth();

    // For every days in the month
    for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= daysInMonth; _u8Day++)
    {
        // Get the current day and the day of the week
        QDate currentDate(sUserBillData.u16Year, sUserBillData.u8Month, _u8Day);
        int dayOfWeek = currentDate.dayOfWeek();

        // If the day is between monday and friday, select it
        if(dayOfWeek < WEEK_END_DAY)
        {
            pUI->tableView->setCurrentIndex(pUI->tableView->model()->index((_u8Day - 1), MORNING_COLUMN));
            pUI->tableView->setCurrentIndex(pUI->tableView->model()->index((_u8Day - 1), AFTERNOON_COLUMN));
        }
    }
}

void Controller_Activities::updateTVA(bool _bValue)
{
    sUserBillData.bIsTVA = _bValue;
    // Save the new value
    poMDUserInfos->setValue(E_MD_ATTR_USER_INFOS_TVA, sUserBillData.bIsTVA);
}

void Controller_Activities::updateBillTerm(uint8_t _u8Index)
{
    bool _isVisible = false;

    u8BillTerm = _u8Index;

    if(u8BillTerm == BILL_TERM_MONTH)
    {
       _isVisible = false;
    }
    else
    {
        _isVisible = true;
    }

    pUI->date_BillTermEdit->setVisible(_isVisible);

    if(bStarted)
    {
        setBillTermDate(false);
        poMDBill->setValue(E_MD_ATTR_BILL_TERM_CHOICE, u8BillTerm);
    }
}

/************ Private functions ******************/
bool Controller_Activities::verifyData(void)
{
    bool _bResult = true;
    QVariant vValue;

    // Get the tableView data for later uses
    getTableData();

    // Load all datas to set it in database
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_TJM, &sUserBillData.u16TJM);
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_URSAFF, &sUserBillData.dUrsaff);
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_VL, &sUserBillData.dVl);
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_TAXES_RATE, &sUserBillData.dTaxeRate);
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_COSTS, &sUserBillData.dCosts);
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_MAX_AE, &sUserBillData.u32MaxAE);

    // Calculate the total of money for a month
    sUserBillData.u32TotalMonth = BillingCalc::monthRevenue(sUserBillData.u16TJM, sUserBillData.dWorkDays);

    // Checks if tva needs to be activated
    checkTVA();

    _bResult = BillingCalc::isValidActivity(sUserBillData.u16Year, sUserBillData.u8Month, sUserBillData.dWorkDays,
                                            sUserBillData.u16TJM, QDate::currentDate().year());

    return _bResult;
}

void Controller_Activities::setTableView(uint16_t _u16Year, uint8_t _u8Month)
{
    QStandardItemModel * _qModel = new QStandardItemModel(pUI->tableView);
    QDate _qDate(_u16Year, _u8Month, FIRST_DAY_IN_MONTH);
    uint8_t _u8DaysInMonth = _qDate.daysInMonth();

    _qModel->setColumnCount(NB_TABLE_COLUMNS);
    pUI->tableView->setModel(_qModel);

    // For every days in the month
    for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= _u8DaysInMonth; _u8Day++)
    {
        // Get the current day and the day of the week
        QDate currentDate(_u16Year, _u8Month, _u8Day);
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
        _qModel->setItem(_u8Day - FIRST_DAY_IN_MONTH, DAY_COLUMN, _qItem1);
        _qModel->setItem(_u8Day - FIRST_DAY_IN_MONTH, MORNING_COLUMN, _qItem2);
        _qModel->setItem(_u8Day - FIRST_DAY_IN_MONTH, AFTERNOON_COLUMN, _qItem3);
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
            sUserBillData.dWorkDays += HALF_DAY;
        }
        // For the afternoon column, check the days selected
        else if (_qIndex.column() == AFTERNOON_COLUMN)
        {
            _u64DaysListAfternoon |= 1 << (_qIndex.row());
            // Add half day for every iteration
            sUserBillData.dWorkDays += HALF_DAY;
        }
    }

    // Copy data into the double variable
    sUserBillData.dDaysListMorning = _u64DaysListMorning;
    sUserBillData.dDaysListAfternoon = _u64DaysListAfternoon;
}

void Controller_Activities::checkTVA(void)
{
    bool _bResult = false;

    // VAT thresholds: revenue of this year with this month, and revenue of last year
    _bResult = BillingCalc::shouldSuggestTva(oDrvSQL.getTotalCAForYearExceptMonth(sUserBillData.u16Year, sUserBillData.u8Month),
                                             sUserBillData.u32TotalMonth,
                                             oDrvSQL.getTotalCAForYear(sUserBillData.u16Year - 1),
                                             sUserBillData.bIsTVA);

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
        poMDUserInfos->setValue(E_MD_ATTR_USER_INFOS_TVA, sUserBillData.bIsTVA);
    }
}

void Controller_Activities::updateMonthGap(void)
{
    // User choice is end of next month
    if(u8BillTerm == BILL_TERM_MONTH)
    {
        const BillingCalc::BillTerm _sTerm = BillingCalc::endOfNextMonthTerm(sUserBillData.u16Year, sUserBillData.u8Month);

        sUserBillData.u8MonthGap = _sTerm.monthGap;
        sUserBillData.sBillTerm = _sTerm.dueDate.toString("dd/MM/yyyy");
    }
    else
    {
        // Get the date in string format
        const QDate _qDate = pUI->date_BillTermEdit->date();

        sUserBillData.sBillTerm = _qDate.toString("dd/MM/yyyy");
        sUserBillData.u8MonthGap = BillingCalc::monthGap(sUserBillData.u8Month, _qDate);
    }
}

void Controller_Activities::setBillTermDate(bool _bStart)
{
    QDate _qDateRange;
    QDate _qDate;
    uint8_t _u8Day = 1;

    if(_bStart)
    {
        _qDateRange.setDate(QDate::currentDate().year(), QDate::currentDate().month(), QDate::currentDate().day());
        _qDate.setDate(QDate::currentDate().year(), QDate::currentDate().month(), QDate::currentDate().day());

        pUI->date_BillTermEdit->setMinimumDate(_qDateRange);
    }
    else
    {
        _qDateRange.setDate(sUserBillData.u16Year, sUserBillData.u8Month, _u8Day);
        _qDate.setDate(sUserBillData.u16Year, sUserBillData.u8Month, _u8Day);

        pUI->date_BillTermEdit->setMinimumDate(_qDateRange);

        // Set the default displayed date
        _u8Day = _qDate.daysInMonth();
        _qDate.setDate(sUserBillData.u16Year, sUserBillData.u8Month, _u8Day);
    }

    // Set maximum date
    _qDateRange = _qDateRange.addMonths(MAX_BILL_TERM_MONTHS);
    pUI->date_BillTermEdit->setMaximumDate(_qDateRange);

    // Set the default date displayed for the user
    _qDate = _qDate.addDays(DEFAULT_DELTA_DAYS);
    pUI->date_BillTermEdit->setDate(_qDate);
}
