#include "controller_menubar.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QLineEdit>
#include "Drivers/driver_sql.h"
#include "Utils/text_utils.h"
#include "Modeldatas/md_user_infos.h"
#include "Modeldatas/md_bill.h"

/****** Defines *******/
#define DEFAULT_TJM (400)
#define DEFAULT_URSAFF (21.3)
#define DEFAULT_VL (2.2)
#define DEFAULT_TAXES (19.5)
#define DEFAULT_COSTS (50)
#define DEFAULT_MAX_AE (77700)
#define MIN_BILL_TERM (0)
#define MAX_BILL_TERM (90)
#define YEARS_TO_SHOW (9)
#define CURRENT_YEAR_INDEX (4)
#define MIN_TAXE_RATE (0)
#define MAX_TAXE_RATE (100)

Controller_MenuBar::Controller_MenuBar()
{

}

Controller_MenuBar::~Controller_MenuBar()
{

}

void Controller_MenuBar::init(Ui::MainWindow * _pUI)
{
    pUI = _pUI;
}

void Controller_MenuBar::displayAbout(void)
{
    QMessageBox::about(this, TEXT_ABOUT, TEXT_ABOUT_PAR);
}

void Controller_MenuBar::displayHowToUse(void)
{
    QMessageBox::information(this, TEXT_HOW_TO_USE, TEXT_HOW_TO_USE_PAR);
}

void Controller_MenuBar::UserDirectorySelection(void)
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
            MD_User_Infos::saveFolderPath(_sFolderPath);
        }
    }
}

void Controller_MenuBar::setUserInformation(void)
{
    QDialog popup(this);
    popup.setWindowTitle(TEXT_USER_INFO);

    QLineEdit * lineEditTJM = new QLineEdit(&popup);
    QLineEdit * lineEditURSAFF = new QLineEdit(&popup);
    QLineEdit * lineEditVL = new QLineEdit(&popup);
    QLineEdit * lineEditTaxes = new QLineEdit(&popup);
    QLineEdit * lineEditCosts = new QLineEdit(&popup);
    QLineEdit * lineEditMaxAE = new QLineEdit(&popup);
    QLabel * labelTJM = new QLabel(KEY_TJM, &popup);
    QLabel * labelURSAFF = new QLabel(TEXT_URSAFF, &popup);
    QLabel * labelVL = new QLabel(TEXT_VL, &popup);
    QLabel * labelTaxes = new QLabel(TEXT_TAXES, &popup);
    QLabel * labelCosts = new QLabel(TEXT_COSTS, &popup);
    QLabel * labelMaxAE = new QLabel(TEXT_MAX_CA, &popup);
    QFormLayout *layout = new QFormLayout;
    uint16_t _u16TJM = DEFAULT_TJM;
    double _dUrsaff = DEFAULT_URSAFF;
    double _dVl = DEFAULT_VL;
    double _dTaxes = DEFAULT_TAXES;
    uint16_t _u16Costs = DEFAULT_COSTS;
    uint32_t _u32MaxAE = DEFAULT_MAX_AE;

    // Set the layout for all label & line edits
    layout->addRow(labelTJM, lineEditTJM);
    layout->addRow(labelURSAFF, lineEditURSAFF);
    layout->addRow(labelVL, lineEditVL);
    layout->addRow(labelTaxes, lineEditTaxes);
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

    /* -------------- LOAD ALL VALUES ---------------------- */
    QVariant vValue;
    if(MD_User_Infos::loadUserData(KEY_TJM, vValue) && vValue.canConvert<uint16_t>()) {
        _u16TJM = vValue.value<uint16_t>();
    }
    if(MD_User_Infos::loadUserData(TEXT_URSAFF, vValue) && vValue.canConvert<double>()) {
        _dUrsaff = vValue.value<double>();
        _dUrsaff *= 100;
    }
    if(MD_User_Infos::loadUserData(TEXT_VL, vValue) && vValue.canConvert<double>()) {
        _dVl = vValue.value<double>();
        _dVl *= 100;
    }
    if(MD_User_Infos::loadUserData(TEXT_TAXES, vValue) && vValue.canConvert<double>()) {
        _dTaxes = vValue.value<double>();
        _dTaxes *= 100;
    }
    if(MD_User_Infos::loadUserData(TEXT_COSTS, vValue) && vValue.canConvert<uint16_t>()) {
        _u16Costs = vValue.value<uint16_t>();
    }
    if(MD_User_Infos::loadUserData(TEXT_MAX_CA, vValue) && vValue.canConvert<uint32_t>()) {
        _u32MaxAE = vValue.value<uint32_t>();
    }
    /* -------------- END LOAD ALL VALUES ---------------------- */

    lineEditTJM->setText(QString::number(_u16TJM));
    lineEditURSAFF->setText(QString::number(_dUrsaff));
    lineEditVL->setText(QString::number(_dVl));
    lineEditTaxes->setText(QString::number(_dTaxes));
    lineEditCosts->setText(QString::number(_u16Costs));
    lineEditMaxAE->setText(QString::number(_u32MaxAE));

    // User has accepted the popup to save the data
    if (popup.exec() == QDialog::Accepted)
    {
        _u16TJM = lineEditTJM->text().toInt();
        _dUrsaff = lineEditURSAFF->text().toDouble() / 100;
        _dVl = lineEditVL->text().toDouble() / 100;
        _dTaxes = lineEditTaxes->text().toDouble() / 100;
        _u16Costs = lineEditCosts->text().toInt();
        _u32MaxAE = lineEditMaxAE->text().toInt();

        MD_User_Infos::saveUserData(KEY_TJM, _u16TJM);
        MD_User_Infos::saveUserData(TEXT_URSAFF, _dUrsaff);
        MD_User_Infos::saveUserData(TEXT_VL, _dVl);
        MD_User_Infos::saveUserData(TEXT_TAXES, _dTaxes);
        MD_User_Infos::saveUserData(TEXT_COSTS, _u16Costs);
        MD_User_Infos::saveUserData(TEXT_MAX_CA, _u32MaxAE);
    }
}

void Controller_MenuBar::editBillName(void)
{
    QDialog popup(this);
    popup.setWindowTitle(TEXT_BILL_NAME);
    QVariant _vValue;
    uint8_t _u8BillChoice = 0;

    // Create widgets
    QLabel * _qBillLabel = new QLabel(TEXT_BILL_CHOICE, &popup);
    QComboBox * _qBillComboBox = new QComboBox(&popup);
    QPushButton * _qSaveButton = new QPushButton(TEXT_SAVE, &popup);
    QPushButton * _qCancelButton = new QPushButton(TEXT_CANCEL, &popup);
    QStringList _qslChoices = {TEXT_MONTH_YEAR, TEXT_NUMBER};
    QVBoxLayout * _qvLayout = new QVBoxLayout(&popup);
    QHBoxLayout * _qhButtonLayout = new QHBoxLayout;

    _qBillComboBox->addItems(_qslChoices);

    // Create vertical layout to organize widgets
    _qvLayout->addWidget(_qBillLabel);
    _qvLayout->addWidget(_qBillComboBox);
    _qhButtonLayout->addWidget(_qSaveButton);
    _qhButtonLayout->addWidget(_qCancelButton);
    _qvLayout->addLayout(_qhButtonLayout);

    // Get the old value saved
    if(MD_Bill::loadBillData(TEXT_BILL_NAME, _vValue) && _vValue.canConvert<uint8_t>()) {
        _u8BillChoice = _vValue.value<uint8_t>();
    }

    // Set the correct index
    _qBillComboBox->setCurrentIndex(_u8BillChoice);

    // User has accepted the popup to save the data
    QObject::connect(_qSaveButton, &QPushButton::released, [&]()
    {
        // Save the choice
        MD_Bill::saveBillData(TEXT_BILL_NAME, (uint8_t)_qBillComboBox->currentIndex());
        popup.close();
    });

    // User has accepted the popup to save the data
    QObject::connect(_qCancelButton, &QPushButton::released, [&]()
    {
        popup.close();
    });

    popup.exec();
}

void Controller_MenuBar::editBillTerm(void)
{
    QDialog popup(this);
    popup.setWindowTitle(TEXT_BILL_TERM);
    QVariant _vValue;
    uint8_t _u8BillTerm = 0;

    // Create widgets
    QLabel * _qBillLabel = new QLabel(TEXT_BILL_TERM_LONG, &popup);
    QLineEdit * _qLineEditBillTerm = new QLineEdit(&popup);
    QPushButton * _qSaveButton = new QPushButton(TEXT_SAVE, &popup);
    QPushButton * _qCancelButton = new QPushButton(TEXT_CANCEL, &popup);
    QStringList _qslChoices = {TEXT_MONTH_YEAR, TEXT_NUMBER};
    QVBoxLayout * _qvLayout = new QVBoxLayout(&popup);
    QHBoxLayout * _qhButtonLayout = new QHBoxLayout;

    // Create vertical layout to organize widgets
    _qvLayout->addWidget(_qBillLabel);
    _qvLayout->addWidget(_qLineEditBillTerm);
    _qhButtonLayout->addWidget(_qSaveButton);
    _qhButtonLayout->addWidget(_qCancelButton);
    _qvLayout->addLayout(_qhButtonLayout);

    // Get the old value saved
    if(MD_Bill::loadBillData(TEXT_BILL_TERM, _vValue) && _vValue.canConvert<uint8_t>()) {
        _u8BillTerm = _vValue.value<uint8_t>();
    }

    // Set the value
    _qLineEditBillTerm->setText(QString::number(_u8BillTerm));

    // User has accepted the popup to save the data
    QObject::connect(_qSaveButton, &QPushButton::released, [&]()
    {
        // The value is not in the bounds -> Tell the user to set a correct value
        if(_qLineEditBillTerm->text().toInt() > MAX_BILL_TERM || _qLineEditBillTerm->text().toInt() < MIN_BILL_TERM)
        {
            QMessageBox::warning(this, TEXT_ERROR, TEXT_WRONG_DATA);
        }
        else
        {
            // Save the choice
            MD_Bill::saveBillData(TEXT_BILL_TERM, (uint8_t)_qLineEditBillTerm->text().toInt());
            popup.close();
        }
    });

    // User has accepted the popup to save the data
    QObject::connect(_qCancelButton, &QPushButton::released, [&]()
    {
        popup.close();
    });

    popup.exec();
}

void Controller_MenuBar::editTaxRate(void)
{
    QDialog popup(this);
    popup.setWindowTitle(TEXT_EDIT_TAXE_RATE);
    double _dTaxeRate = 0.0;

    // Create widgets
    QLabel * _qYearLabel = new QLabel(TEXT_YEAR, &popup);
    QComboBox * _qTaxeComboBox = new QComboBox(&popup);
    QLabel * _qTaxeRateLabel = new QLabel(TEXT_TAXE_RATE, &popup);
    QLineEdit * _qLineEditTaxeRate = new QLineEdit(&popup);
    QPushButton * _qSaveButton = new QPushButton(TEXT_SAVE, &popup);
    QPushButton * _qCancelButton = new QPushButton(TEXT_CANCEL, &popup);
    QVBoxLayout * _qvLayout = new QVBoxLayout(&popup);
    QHBoxLayout * _qhButtonLayout = new QHBoxLayout;
    QHBoxLayout * _qhYearLayout = new QHBoxLayout;
    QHBoxLayout * _qhTaxeRateLayout = new QHBoxLayout;

    // Fill layout to organize widgets
    _qhYearLayout->addWidget(_qYearLabel);
    _qhYearLayout->addWidget(_qTaxeComboBox);
    _qvLayout->addLayout(_qhYearLayout);
    _qhTaxeRateLayout->addWidget(_qTaxeRateLabel);
    _qhTaxeRateLayout->addWidget(_qLineEditTaxeRate);
    _qvLayout->addLayout(_qhTaxeRateLayout);
    _qhButtonLayout->addWidget(_qSaveButton);
    _qhButtonLayout->addWidget(_qCancelButton);
    _qvLayout->addLayout(_qhButtonLayout);

    // Init combobox text for years
    for(uint8_t _u8I = 0; _u8I < YEARS_TO_SHOW; _u8I++)
    {
        _qTaxeComboBox->addItem(QString::number(QDate::currentDate().year() - CURRENT_YEAR_INDEX + _u8I));
    }

    // Set the correct index
    _qTaxeComboBox->setCurrentIndex(CURRENT_YEAR_INDEX);
    _dTaxeRate = Driver_SQL::getMaxTaxeRateForYear(_qTaxeComboBox->currentText().toInt()) * 100;
    _qLineEditTaxeRate->setText(QString::number(_dTaxeRate));

    // User has accepted the popup to save the data
    QObject::connect(_qSaveButton, &QPushButton::released, [&]()
    {
        if(_qLineEditTaxeRate->text().toInt() > MAX_TAXE_RATE || _qLineEditTaxeRate->text().toInt() < MIN_TAXE_RATE)
        {
            QMessageBox::warning(this, TEXT_ERROR, TEXT_WRONG_DATA);
        }
        else
        {
            // Save the new value in database for all months
            _dTaxeRate = _qLineEditTaxeRate->text().toDouble() / 100;
            Driver_SQL::setTaxeRateForAllMonthsInYear(_qTaxeComboBox->currentText().toInt(), _dTaxeRate);
            popup.close();
        }
    });

    // User has accepted the popup to save the data
    QObject::connect(_qCancelButton, &QPushButton::released, [&]()
    {
        popup.close();
    });

    popup.exec();
}
