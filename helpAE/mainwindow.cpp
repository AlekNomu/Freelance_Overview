/********* Includes ********/
#include "mainwindow.h"
#include "qlineedit.h"
#include "ui_mainwindow.h"
#include "QDate"
#include <QDesktopServices>
#include <QUrl>
#include <QDir>
#include <QIcon>
#include <QStandardItemModel>
#include "text_utils.h"
#include <QFileDialog>
#include <QSettings>
#include <QPalette>
#include <QStyleFactory>
#include <QFormLayout>

/********* Defines ********/
#define MIN_YEAR (2000)
#define MAX_DAYS_IN_MONTH (31)
#define MIN_DAYS_IN_MONTH (0)
#define MAX_TJM (2000)
#define YEAR_TO_SHOW (16)
#define DEFAULT_TJM "400"
#define DEFAULT_URSAFF "21.3"
#define DEFAULT_VL "2.2"
#define DEFAULT_COSTS "50"
#define DEFAULT_MAX_AE "77700"

#define MORNING_COLUMN (1)
#define AFTERNOON_COLUMN (2)

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Add signals for the about and how to use slot
    connect(ui->actionAbout, SIGNAL(triggered()), this, SLOT(about()));
    connect(ui->actionHow_to_use, SIGNAL(triggered()), this, SLOT(how_to_use()));
    connect(ui->actionOutputFolderPathPopup, SIGNAL(triggered()), this, SLOT(FolderSelectionPopup()));
    connect(ui->actionInformations, SIGNAL(triggered()), this, SLOT(setInformationsPopup()));

    // Set the style of the application
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    QPalette dark_palette = QPalette();
    dark_palette.setColor(QPalette::Window, QColor(53, 53, 53));
    dark_palette.setColor(QPalette::WindowText, Qt::white);
    dark_palette.setColor(QPalette::Base, QColor(35, 35, 35));
    dark_palette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
    dark_palette.setColor(QPalette::ToolTipBase, QColor(25, 25, 25));
    dark_palette.setColor(QPalette::ToolTipText, Qt::white);
    dark_palette.setColor(QPalette::Text, Qt::white);
    dark_palette.setColor(QPalette::Button, QColor(53, 53, 53));
    dark_palette.setColor(QPalette::ButtonText, Qt::white);
    dark_palette.setColor(QPalette::BrightText, Qt::red);
    dark_palette.setColor(QPalette::Link, QColor(42, 130, 218));
    dark_palette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    dark_palette.setColor(QPalette::HighlightedText, QColor(35, 35, 35));
    dark_palette.setColor(QPalette::Active, QPalette::Button, QColor(53, 53, 53));
    dark_palette.setColor(QPalette::Disabled, QPalette::ButtonText, Qt::darkGray);
    dark_palette.setColor(QPalette::Disabled, QPalette::WindowText, Qt::darkGray);
    dark_palette.setColor(QPalette::Disabled, QPalette::Text, Qt::darkGray);
    dark_palette.setColor(QPalette::Disabled, QPalette::Light, QColor(53, 53, 53));
    QApplication::setPalette(dark_palette);

    // Init combobox text
    for(uint8_t _u8I = 0; _u8I < MONTH_NAMES_EN.size(); _u8I++)
    {
        ui->comboBox->addItem(MONTH_NAMES_EN.at(_u8I));
        ui->comboBoxPDF->addItem(MONTH_NAMES_EN.at(_u8I));
    }

    // Init combobox text
    for(uint8_t _u8I = 0; _u8I < YEAR_TO_SHOW; _u8I++)
    {
        ui->comboBox_year1->addItem(QString::number(QDate::currentDate().year() - 1 + _u8I));
        ui->comboBoxYearPDF->addItem(QString::number(QDate::currentDate().year() - 1 + _u8I));
    }

    ui->comboBox_year1->setCurrentIndex(1);
    ui->comboBoxYearPDF->setCurrentIndex(1);

    // Initialize folder path for output files
    sFolderPath = loadFolderPath();
    oConvertToExcel.setOutputPath(sFolderPath);
    oConvertToWord.setOutputPath(sFolderPath);

    /* -------- Init of the excel msg box -------------- */
    msgBoxExcel.setWindowTitle(TEXT_SUCCESS);
    msgBoxExcel.setText(TEXT_OPEN_FILE);

    // Add 2 buttons for Excel popup
    btnOptionOpenExcel = msgBoxExcel.addButton(TEXT_YES, QMessageBox::YesRole);
    btnOptionOKExcel = msgBoxExcel.addButton(TEXT_NO, QMessageBox::NoRole);

    // Create the path for the output file
    sFilePathExcel = sFolderPath + "/" + "information_AE.xlsx";
    /* -------- End of init of the excel msg box -------------- */

    /* -------- Init of the PDF msg box -------------- */
    msgBoxPDF.setWindowTitle(TEXT_SUCCESS);
    msgBoxPDF.setText(TEXT_OPEN_FILE);

    // Add 2 buttons for the PDF popup
    btnOptionOpenPDF = msgBoxPDF.addButton(TEXT_YES, QMessageBox::YesRole);
    btnOptionOKPDF = msgBoxPDF.addButton(TEXT_NO, QMessageBox::NoRole);
    /* -------- End of init of the PDF msg box -------------- */

    init();

    ui->tableView->resize(ui->tableView->horizontalHeader()->length(), ui->tableView->verticalHeader()->length());
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::init(void)
{
    memset(&strDataJson, 0, sizeof(strDataJson));

    dUrsaff = 0.213;
    dVl = 0.022;
    u16Costs = 50;
    u32MaxAE = 77700;

    // Init months, current month - 1 because our array starts at 0
    u8Month = QDate::currentDate().month();
    ui->comboBox->setCurrentIndex((u8Month - 1));
    strDataJson.sMonth = ui->comboBox->currentText();

    ui->comboBoxPDF->setCurrentIndex((u8Month - 1));

    // init years
    strDataJson.u16Year = (uint16_t)ui->comboBox_year1->currentText().toInt();

    // init TJM
    QVariant vValue;
    if(loadUserData(KEY_TJM, vValue) && vValue.canConvert<uint16_t>())
    {
        strDataJson.u16TJM = vValue.value<uint16_t>();
    }
    else
    {
        strDataJson.u16TJM = 400;
    }

    // Init the listview with all the days of the current month
    setTableView(strDataJson.u16Year, u8Month);
}

bool MainWindow::verifyData(void)
{
    bool _bResult = true;

    // Get the tableView data for later uses
    getTableData();

    // Check the year
    if(strDataJson.u16Year <= MIN_YEAR)
    {
        _bResult = false;
    }
    else if(strDataJson.u16Year > QDate::currentDate().year())
    {
        _bResult = false;
    }

    // Check the month
    if(MONTH_NAMES_EN.contains(strDataJson.sMonth, Qt::CaseInsensitive) == false)
    {
        _bResult = false;
    }

    // Check number of work days
    if(strDataJson.dWorkDays > MAX_DAYS_IN_MONTH)
    {
        _bResult = false;
    }
    else if(strDataJson.dWorkDays <= MIN_DAYS_IN_MONTH)
    {
        _bResult = false;
    }

    if(strDataJson.u16TJM > MAX_TJM)
    {
        _bResult = false;
    }

    return _bResult;
}

void MainWindow::setTableView(uint16_t _u16Year, uint8_t _u8Month)
{
    QStandardItemModel * _qModel = new QStandardItemModel(ui->tableView);
    QDate _qDate(_u16Year, _u8Month, FIRST_DAY_IN_MONTH);
    uint8_t _u8DaysInMonth = _qDate.daysInMonth();

    _qModel->setColumnCount(3);
    ui->tableView->setModel(_qModel);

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
        _qModel->setItem(_u8Day - FIRST_DAY_IN_MONTH, 0, _qItem1); // column 0
        _qModel->setItem(_u8Day - FIRST_DAY_IN_MONTH, 1, _qItem2); // column 1
        _qModel->setItem(_u8Day - FIRST_DAY_IN_MONTH, 2, _qItem3); // column 2
    }

    // Resize columns to fit the contents
    ui->tableView->resizeColumnsToContents();
}

void MainWindow::getTableData(void)
{
    uint64_t _u64DaysListMorning = 0;
    uint64_t _u64DaysListAfternoon = 0;

    // Reset the days list before we set it again
    strDataJson.dDaysListMorning = 0;
    strDataJson.dDaysListAfternoon = 0;
    strDataJson.dWorkDays = 0;

    // Get all the selected indexes
    qSelectedIndexes = ui->tableView->selectionModel()->selectedIndexes();

    // Set the days list for every elements selected and add a work day
    foreach (QModelIndex _qIndex, qSelectedIndexes)
    {
        // For the morning column, check the days selected
        if (_qIndex.column() == MORNING_COLUMN)
        {
            _u64DaysListMorning |= 1 << (_qIndex.row());
            // Add half day for every iteration
            strDataJson.dWorkDays += 0.5;
        }
        // For the afternoon column, check the days selected
        else if (_qIndex.column() == AFTERNOON_COLUMN)
        {
            _u64DaysListAfternoon |= 1 << (_qIndex.row());
            // Add half day for every iteration
            strDataJson.dWorkDays += 0.5;
        }
    }

    // Copy data into the double variable
    strDataJson.dDaysListMorning = _u64DaysListMorning;
    strDataJson.dDaysListAfternoon = _u64DaysListAfternoon;
}

void MainWindow::on_jsonToExcel_button_released()
{
    if(verifyData())
    {
        oParseJson.setData(strDataJson);
    }
    else
    {
        // Don't go to next parts because the data are wrong.
        QMessageBox::warning(this, TEXT_WRONG_DATA, TEXT_WRONG_DATA_LONG);
        return;
    }

    oConvertToExcel.setData(dUrsaff, dVl, u16Costs, u32MaxAE);

    // Verify is the data exists before
    if(!oConvertToExcel.convert())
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
        else if (msgBoxExcel.clickedButton() == btnOptionOKExcel)
        {
            // User has accepted the popup
        }
    }
}

void MainWindow::on_BillingPDF_button_released()
{
    QString _sOutputFilePath; // Output pdf path

    // Call the function to do the PDF file
    switch(oConvertToWord.getDataFromJson(ui->comboBoxYearPDF->currentText().toInt(), ui->comboBoxPDF->currentText(), &_sOutputFilePath))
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

void MainWindow::on_comboBox_year1_currentIndexChanged(int index)
{
    strDataJson.u16Year = (uint16_t)ui->comboBox_year1->currentText().toInt();

    // check the min year before that
    if(strDataJson.u16Year >= MIN_YEAR)
    {
        // Set the list view when the year change
        setTableView(strDataJson.u16Year, u8Month);
    }
}

void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    u8Month = index + 1;
    strDataJson.sMonth = MONTH_NAMES_EN.at(index);

    // Set the list view when the year change
    setTableView(strDataJson.u16Year, u8Month);
}

void MainWindow::on_selectDaysToWork_button_released()
{
    ui->tableView->clearSelection();

    // Get number of days in the month
    QDate _qDate(strDataJson.u16Year, (MONTH_NAMES_EN.indexOf(strDataJson.sMonth) + 1), FIRST_DAY_IN_MONTH);
    int daysInMonth = _qDate.daysInMonth();

    // For every days in the month
    for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= daysInMonth; _u8Day++)
    {
        // Get the current day and the day of the week
        QDate currentDate(strDataJson.u16Year, (MONTH_NAMES_EN.indexOf(strDataJson.sMonth) + 1), _u8Day);
        int dayOfWeek = currentDate.dayOfWeek();

        // If the day is between monday and friday, select it
        if(dayOfWeek < WEEK_END_DAY)
        {
            ui->tableView->setCurrentIndex(ui->tableView->model()->index((_u8Day - 1), 1));
            ui->tableView->setCurrentIndex(ui->tableView->model()->index((_u8Day - 1), 2));
        }
    }
}

void MainWindow::on_unselectDaysToWork_button_released()
{
    ui->tableView->clearSelection();
}

void MainWindow::about(void)
{
    QMessageBox::about(this, TEXT_ABOUT, TEXT_ABOUT_PAR);
}

void MainWindow::how_to_use(void)
{
    QMessageBox::information(this, TEXT_HOW_TO_USE, TEXT_HOW_TO_USE_PAR);
}

void MainWindow::FolderSelectionPopup(void)
{
    QMessageBox _qMessageBox;

    _qMessageBox.setIcon(QMessageBox::Information);
    _qMessageBox.setText(TEXT_SELECT_FOLDER);

    QPushButton* _bSelectButton = _qMessageBox.addButton(tr(TEXT_SELECT), QMessageBox::ActionRole);
    QPushButton* _bCancelButton = _qMessageBox.addButton(tr(TEXT_CANCEL), QMessageBox::RejectRole);

    _qMessageBox.setDefaultButton(_bSelectButton);

    _qMessageBox.exec();

    // If user press select, he chooses a folder
    if (_qMessageBox.clickedButton() == _bSelectButton)
    {
        QString _sFolderPath = QFileDialog::getExistingDirectory(this, tr(TEXT_SELECT_FOLDER), QDir::homePath());

        // If the folder path is not wrong, save it
        if (!_sFolderPath.isEmpty())
        {
            sFolderPath = _sFolderPath;
            QMessageBox::information(this, TEXT_FOLDER_SELECTED, TEXT_PATH_SELECTED + sFolderPath);

            // Set new infos
            sFilePathExcel = sFolderPath + "/" + "information_AE.xlsx";
            oConvertToExcel.setOutputPath(sFolderPath);
            oConvertToWord.setOutputPath(sFolderPath);

            saveFolderPath(_sFolderPath);
        }
    }
}

void MainWindow::setInformationsPopup(void)
{
    QDialog popup(this);
    popup.setWindowTitle(TEXT_USER_INFO);

    QLineEdit * lineEditTJM = new QLineEdit(&popup);
    QLineEdit * lineEditURSAFF = new QLineEdit(&popup);
    QLineEdit * lineEditVL = new QLineEdit(&popup);
    QLineEdit * lineEditCosts = new QLineEdit(&popup);
    QLineEdit * lineEditMaxAE = new QLineEdit(&popup);

    QLabel * labelTJM = new QLabel(KEY_TJM, &popup);
    QLabel * labelURSAFF = new QLabel(TEXT_URSAFF, &popup);
    QLabel * labelVL = new QLabel(TEXT_VL, &popup);
    QLabel * labelCosts = new QLabel(TEXT_COSTS, &popup);
    QLabel * labelMaxAE = new QLabel(TEXT_MAX_CA, &popup);

    // Set the layout for all label & line edits
    QFormLayout *layout = new QFormLayout;
    layout->addRow(labelTJM, lineEditTJM);
    layout->addRow(labelURSAFF, lineEditURSAFF);
    layout->addRow(labelVL, lineEditVL);
    layout->addRow(labelCosts, lineEditCosts);
    layout->addRow(labelMaxAE, lineEditMaxAE);

    // Add save & cancel buttons
    QPushButton *saveButton = new QPushButton(TEXT_SAVE, &popup);
    QPushButton *cancelButton = new QPushButton(TEXT_CANCEL, &popup);

    // Set the final layout with the buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(saveButton);
    buttonLayout->addWidget(cancelButton);
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addLayout(layout);
    mainLayout->addLayout(buttonLayout);

    popup.setLayout(mainLayout);

    // Add events for buttons
    connect(saveButton, &QPushButton::clicked, &popup, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, &popup, &QDialog::reject);

    QVariant vValue;
    if(loadUserData(KEY_TJM, vValue) && vValue.canConvert<uint16_t>()) {
        strDataJson.u16TJM = vValue.value<uint16_t>();
    }
    if(loadUserData(TEXT_URSAFF, vValue) && vValue.canConvert<double>()) {
        dUrsaff = vValue.value<double>();
        dUrsaff *= 100;
    }
    if(loadUserData(TEXT_VL, vValue) && vValue.canConvert<double>()) {
        dVl = vValue.value<double>();
        dVl *= 100;
    }
    if(loadUserData(TEXT_COSTS, vValue) && vValue.canConvert<uint16_t>()) {
        u16Costs = vValue.value<uint16_t>();
    }
    if(loadUserData(TEXT_MAX_CA, vValue) && vValue.canConvert<uint32_t>()) {
        u32MaxAE = vValue.value<uint32_t>();
    }

    lineEditTJM->setText(QString::number(strDataJson.u16TJM));
    lineEditURSAFF->setText(QString::number(dUrsaff));
    lineEditVL->setText(QString::number(dVl));
    lineEditCosts->setText(QString::number(u16Costs));
    lineEditMaxAE->setText(QString::number(u32MaxAE));

    // User has accepted the popup to save the data
    if (popup.exec() == QDialog::Accepted)
    {
        strDataJson.u16TJM = lineEditTJM->text().toInt();
        dUrsaff = lineEditURSAFF->text().toDouble() / 100;
        dVl = lineEditVL->text().toDouble() / 100;
        u16Costs = lineEditCosts->text().toInt();
        u32MaxAE = lineEditMaxAE->text().toInt();

        saveUserData(KEY_TJM, strDataJson.u16TJM);
        saveUserData(TEXT_URSAFF, dUrsaff);
        saveUserData(TEXT_VL, dVl);
        saveUserData(TEXT_COSTS, u16Costs);
        saveUserData(TEXT_MAX_CA, u32MaxAE);
    }
}

void MainWindow::saveFolderPath(QString _sFolderPath)
{
    QSettings settings("Alek's", "helpAE");
    settings.setValue(TEXT_FOLDERPATH, _sFolderPath);
}

QString MainWindow::loadFolderPath(void)
{
    QSettings settings("Alek's", "helpAE");
    QString _sFolderPath = settings.value(TEXT_FOLDERPATH, QDir::homePath()).toString();

    QDir _qDir(_sFolderPath);

    // Verify is the folder exists
    if (!_qDir.exists())
    {
        // Use the default folder if it does not exist
        _sFolderPath = QDir::homePath();
        saveFolderPath(_sFolderPath); // Enregistrer le nouveau chemin par défaut
    }

    return _sFolderPath;
}

void MainWindow::saveUserData(QString _sName, const QVariant& _vValue)
{
    QSettings settings("Alek's", "helpAE");
    settings.setValue(_sName, _vValue);
}

bool MainWindow::loadUserData(QString _sName,  QVariant& _vValue)
{
    QSettings settings("Alek's", "helpAE");

    if (settings.contains(_sName))
    {
        _vValue = settings.value(_sName);
        return true;
    }

    return false;
}
