/********* Includes ********/
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QDate"
#include "string.h"
#include <QDesktopServices>
#include <QUrl>
#include <QDir>
#include <QIcon>
#include <QStandardItemModel>

/********* Defines ********/
#define MIN_YEAR (2000)
#define MAX_DAYS_IN_MONTH (31)
#define MIN_DAYS_IN_MONTH (0)
#define FIRST_DAY_IN_MONTH (1)
#define WEEK_END_DAY (6)
#define MAX_TJM (2000)

// https://www.google.com/search?q=word+facture+ind%C3%A9pendant+micro+entrepreneur+developpeur&tbm=isch&ved=2ahUKEwiC2cautq7-AhVBokwKHeKYAqYQ2-cCegQIABAA&oq=word+facture+ind%C3%A9pendant+micro+entrepreneur+developpeur&gs_lcp=CgNpbWcQAzoECCMQJ1CAEVjJJWDbJmgAcAB4AIABL4gBgAaSAQIyMJgBAKABAaoBC2d3cy13aXotaW1nwAEB&sclient=img&ei=DO07ZIKjFcHEsgLisYqwCg&bih=937&biw=1920&rlz=1C1GCEA_enFR982FR982#imgrc=SKJ7r-Y-2u4O3M
/********* Attributes ********/
const QStringList MONTH_NAMES_EN = {
    "Janvier", "Février", "Mars", "Avril", "Mai", "Juin", "Juillet", "Août", "Septembre", "Octobre", "Novembre", "Décembre"
};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setMinimumWidth(this->width());
    this->setMinimumHeight(this->height());
    ui->menubar->setMinimumWidth(this->width());
    this->setWindowTitle("Billing for smol companies");
    QIcon icon(":/icons/help_AE_icon.ico");
    this->setWindowIcon(icon);

    connect(ui->actionAbout, SIGNAL(triggered()), this, SLOT(about()));
    connect(ui->actionHow_to_use, SIGNAL(triggered()), this, SLOT(how_to_use()));

    // Init combobox text
    for(uint8_t _u8I = 0; _u8I < MONTH_NAMES_EN.size(); _u8I++)
    {
        ui->comboBox->addItem(MONTH_NAMES_EN.at(_u8I));
        ui->comboBoxPDF->addItem(MONTH_NAMES_EN.at(_u8I));
    }

    /* -------- Init of the excel msg box -------------- */
    msgBoxExcel.setWindowTitle("Succès");
    msgBoxExcel.setText("Voulez-vous ouvrir le fichier ?");

    // Add 2 buttons
    btnOptionOpenExcel = msgBoxExcel.addButton("Oui", QMessageBox::YesRole);
    btnOptionOKExcel = msgBoxExcel.addButton("Non", QMessageBox::NoRole);

    // Create the path for the output file
    sFilePathExcel = QDir::current().absolutePath() + "/" + "information_AE.xlsx";
    /* -------- End of init of the excel msg box -------------- */

    /* -------- Init of the PDF msg box -------------- */
    msgBoxPDF.setWindowTitle("Succès");
    msgBoxPDF.setText("Voulez-vous ouvrir le fichier ?");

    // Add 2 buttons
    btnOptionOpenPDF = msgBoxPDF.addButton("Oui", QMessageBox::YesRole);
    btnOptionOKPDF = msgBoxPDF.addButton("Non", QMessageBox::NoRole);
    /* -------- End of init of the PDF msg box -------------- */

    init();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::init(void)
{
    memset(&strDataJson, 0, sizeof(strDataJson));

    // Initialize correct year and month
    ui->lineEdit_year->setText(QString::number(QDate::currentDate().year()));
    ui->lineEdit_yearPDF->setText(QString::number(QDate::currentDate().year()));

    // Init months, current month - 1 because our array starts at 0
    u8Month = QDate::currentDate().month();
    ui->comboBox->setCurrentIndex((u8Month - 1));
    strDataJson.sMonth = ui->comboBox->currentText();

    ui->comboBoxPDF->setCurrentIndex((u8Month - 1));

    // init years
    sYear = ui->lineEdit_year->text();
    strDataJson.u16Year = (uint16_t)sYear.toInt();

    // init TJM
    sTJM = ui->lineEdit_TJM->text();
    strDataJson.u16TJM = sTJM.toInt();

    setListView(strDataJson.u16Year, u8Month);
}

bool MainWindow::verifyData(void)
{
    bool _bResult = true;
    uint64_t _u64DaysList = 0;

    // Reset the days list before we set it again
    strDataJson.dDaysList = 0;
    strDataJson.dWorkDays = 0;

    // Get all the selected indexes
    qSelectedIndexes = ui->listView->selectionModel()->selectedIndexes();

    // Set the days list for every elements selected and add a work day
    foreach (QModelIndex _qIndex, qSelectedIndexes)
    {
        _u64DaysList |= 1 << (_qIndex.row());
        strDataJson.dWorkDays++;
    }

    // Copy data into the double variable
    strDataJson.dDaysList = _u64DaysList;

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

void MainWindow::setListView(uint16_t _u16Year, uint8_t _u8Month)
{
    QStandardItemModel * _qModel = new QStandardItemModel(ui->listView);
    QDate _qDate(_u16Year, _u8Month, FIRST_DAY_IN_MONTH);
    int daysInMonth = _qDate.daysInMonth();

    ui->listView->setModel(_qModel);

    // For every days in the month
    for (uint8_t _u8Day = FIRST_DAY_IN_MONTH; _u8Day <= daysInMonth; _u8Day++)
    {
        // Get the current day and the day of the week
        QDate currentDate(_u16Year, _u8Month, _u8Day);
        int dayOfWeek = currentDate.dayOfWeek();

        // Get the day name and uppercase on the first case
        QString _sDayName = QLocale(QLocale::system()).dayName(dayOfWeek, QLocale::LongFormat);
        QString _sCapitalizedDayName = _sDayName.left(1).toUpper() + _sDayName.mid(1);

        // Add the items to the list
        QStandardItem * _qItem = new QStandardItem(QString("%1 %2").arg(_sCapitalizedDayName, QString::number(_u8Day)));
        _qModel->appendRow(_qItem);
    }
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
        QMessageBox::warning(this, "Données incohérentes", "Les données sont incorrectes.");
        return;
    }

    // Verify is the data exists before
    if(!oConvertToExcel.convert())
    {
        QMessageBox::critical(this, "Erreur", "Aucune information n'a été entrée auparavant.");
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
                QMessageBox::critical(this, "Erreur", "Le fichier n'existe pas.");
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
    QString _sYearPDF;
    QString _sOutputFilePath; // Output pdf path

    _sYearPDF = ui->lineEdit_yearPDF->text();
    // Call the function to do the PDF file
    switch(oConvertToWord.getDataFromJson(_sYearPDF.toInt(), ui->comboBoxPDF->currentText(), &_sOutputFilePath))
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
                    QMessageBox::critical(this, "Erreur", "Le fichier n'existe pas.");
                }
            }
            break;
        case E_ERROR_JSON_WRONG:
            QMessageBox::critical(this, "Erreur", "Le fichier n'existe pas.");
            break;
        case E_ERROR_NO_YEAR:
            QMessageBox::critical(this, "Erreur", "Cette année n'a jamais été remplie.");
            break;
        case E_ERROR_NO_MONTH:
            QMessageBox::critical(this, "Erreur", "Ce mois n'a jamais été rempli pour cette année là.");
            break;
        case E_ERROR_NO_DATA:
            QMessageBox::critical(this, "Erreur", "Il n'y a pas de données pour ce mois-ci.");
            break;
        case E_ERROR_PYTHON_NO_PATH:
            QMessageBox::critical(this, "Erreur", "Votre python est mal configuré ou non installé.");
            break;
        default:
            break;
    }
}

void MainWindow::on_lineEdit_year_textEdited(const QString &arg1)
{
    sYear = arg1;
    strDataJson.u16Year = sYear.toInt();

    // check the min year before that
    if(strDataJson.u16Year >= MIN_YEAR)
    {
        // Set the list view when the year change
        setListView(strDataJson.u16Year, u8Month);
    }
}

void MainWindow::on_lineEdit_TJM_editingFinished()
{
    sTJM = ui->lineEdit_TJM->text();
    strDataJson.u16TJM = sTJM.toInt();
}

void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    u8Month = index + 1;
    strDataJson.sMonth = MONTH_NAMES_EN.at(index);

    // Set the list view when the year change
    setListView(strDataJson.u16Year, u8Month);
}

void MainWindow::on_selectDaysToWork_button_released()
{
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
            ui->listView->setCurrentIndex(ui->listView->model()->index((_u8Day - 1), 0));
        }
    }
}

void MainWindow::on_unselectDaysToWork_button_released()
{
    ui->listView->clearSelection();
}

void MainWindow::about(void)
{
    QMessageBox::about(this, "About ...", "Outils de génération de facture et Excel pour les AE\n\nAlek's Company using only\n\nCopyright 2022, Nomu's production\n\nThe program is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.");
}

void MainWindow::how_to_use(void)
{
    QMessageBox::information(this, "How to use", "Il faut installer python et ajouter PYTHONPATH avec le chemin vers votre interpréteur python dans vos variables d'environnements. Il faut aussi les librairies python : docx & docx2pdf");
}
