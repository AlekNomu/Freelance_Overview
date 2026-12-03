/********* Includes ********/
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QIcon>
#include <QPalette>
#include <QStyleFactory>
#include "text_utils.h"


/********* Defines ********/

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setMinimumWidth(this->width());
    this->setMinimumHeight(this->height());
    ui->menubar->setMinimumWidth(this->width());
    this->setWindowTitle(TEXT_APP_TITLE);
    this->setWindowIcon(QIcon(":/icons/img/freelance_overview.ico"));

    // Add signals for the about and how to use slot
    connect(ui->actionAbout, SIGNAL(triggered()), this, SLOT(about()));
    connect(ui->actionHow_to_use, SIGNAL(triggered()), this, SLOT(how_to_use()));
    connect(ui->actionOutputFolderPathPopup, SIGNAL(triggered()), this, SLOT(FolderSelectionPopup()));
    connect(ui->actionEditUserDatas, SIGNAL(triggered()), this, SLOT(setUserDatasPopup()));
    connect(ui->actionEditBillName, SIGNAL(triggered()), this, SLOT(editBillName()));
    connect(ui->actionEditTaxRate, SIGNAL(triggered()), this, SLOT(editTaxRate()));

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

    initModelDatas();

    oCtrlActivities.init(ui, &oMDUserInfos, &oMDBill);
    oCtrlBilling.init(ui, &oMDBill);
    oCtrlMenuBar.init(ui, &oMDUserInfos, &oMDBill);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initModelDatas(void)
{
    oMDUserInfos.init();
    oMDBill.init();

    Mgt_ModelData::poModelData[MODELDATA_USER_INFOS] = &oMDUserInfos;
    Mgt_ModelData::poModelData[MODELDATA_BILL] = &oMDBill;

    // No protection needed because we are mono thread
    for(uint8_t _u8I = 0; _u8I < MODELDATA_NB; _u8I++)
    {
        if(Mgt_ModelData::poModelData[_u8I] != NULL)
        {
            Mgt_ModelData::poModelData[_u8I]->disableProtection();
        }
    }
}

void MainWindow::on_generate_Excel_button_released()
{
    oCtrlActivities.generateExcel();
}

void MainWindow::on_BillingPDF_button_released()
{
    oCtrlBilling.generateBill();
}

void MainWindow::on_yearActicity_comboBox_currentIndexChanged(int index)
{
    oCtrlActivities.updateYear();
}

void MainWindow::on_monthActivity_comboBox_currentIndexChanged(int index)
{
    oCtrlActivities.updateMonth((uint8_t)index);
}

void MainWindow::on_selectDaysToWork_button_released()
{
    oCtrlActivities.selectWorkableDays();
}

void MainWindow::on_unselectDaysToWork_button_released()
{
    oCtrlActivities.clearDaysSelection();
}

void MainWindow::on_addBill_button_released()
{
    oCtrlActivities.addBilling();
}

void MainWindow::on_deleteBill_button_released()
{
    oCtrlActivities.deleteBilling();
}

void MainWindow::on_checkBox_TVA_stateChanged(int arg1)
{
    bool _bValue = (bool)arg1;

    oCtrlActivities.updateTVA(_bValue);
}

void MainWindow::about(void)
{
    oCtrlMenuBar.displayAbout();
}

void MainWindow::how_to_use(void)
{
    oCtrlMenuBar.displayHowToUse();
}

void MainWindow::FolderSelectionPopup(void)
{
    oCtrlMenuBar.UserDirectorySelection();
}

void MainWindow::setUserDatasPopup(void)
{
    oCtrlMenuBar.setUserInformation();
}

void MainWindow::editBillName(void)
{
    oCtrlMenuBar.editBillName();
}

void MainWindow::editTaxRate(void)
{
    oCtrlMenuBar.editTaxRate();
}

void MainWindow::on_BillTermChoice_comboBox_currentIndexChanged(int index)
{
    oCtrlActivities.updateBillTerm(index);
}
