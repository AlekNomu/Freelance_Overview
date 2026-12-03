#include "controller_menubar.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QLineEdit>
#include "driver_sql.h"
#include "text_utils.h"
#include <QMessageBox>

/****** Constants *******/
constexpr uint8_t YEARS_TO_SHOW = 9;      /**< Years listed in the tax rate selector */
constexpr uint8_t CURRENT_YEAR_INDEX = 4; /**< Index of the current year in that selector (4 previous years first) */
constexpr double PERCENT = 100;           /**< Rates are saved as 0.213 and shown as 21.3 % */

Controller_MenuBar::Controller_MenuBar()
{

}

Controller_MenuBar::~Controller_MenuBar()
{

}

void Controller_MenuBar::init(Ui::MainWindow * _pUI, MD_User_Infos * _poMdUserInfos, MD_Bill * _poMdBill)
{
    pUI = _pUI;
    poMDUserInfos = _poMdUserInfos;
    poMDBill = _poMdBill;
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
            poMDUserInfos->setValue(E_MD_ATTR_USER_INFOS_FOLDER_PATH, _sFolderPath);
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
    double _dCosts = DEFAULT_COSTS;
    uint32_t _u32MaxAE = DEFAULT_MAX_AE;
    bool _bCorrectDatas = true;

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
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_TJM, &_u16TJM);
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_URSAFF, &_dUrsaff);
    _dUrsaff *= PERCENT;
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_VL, &_dVl);
    _dVl *= PERCENT;
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_TAXES_RATE, &_dTaxes);
    _dTaxes *= PERCENT;
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_COSTS, &_dCosts);
    poMDUserInfos->getValue(E_MD_ATTR_USER_INFOS_MAX_AE, &_u32MaxAE);
    /* -------------- END LOAD ALL VALUES ---------------------- */

    lineEditTJM->setText(QString::number(_u16TJM));
    lineEditURSAFF->setText(QString::number(_dUrsaff));
    lineEditVL->setText(QString::number(_dVl));
    lineEditTaxes->setText(QString::number(_dTaxes));
    lineEditCosts->setText(QString::number(_dCosts));
    lineEditMaxAE->setText(QString::number(_u32MaxAE));

    // User has accepted the popup to save the data
    if (popup.exec() == QDialog::Accepted)
    {
        _u16TJM = lineEditTJM->text().toInt();
        _dUrsaff = lineEditURSAFF->text().toDouble() / PERCENT;
        _dVl = lineEditVL->text().toDouble() / PERCENT;
        _dTaxes = lineEditTaxes->text().toDouble() / PERCENT;
        _dCosts = lineEditCosts->text().toInt();
        _u32MaxAE = lineEditMaxAE->text().toInt();

        // Set security on data
        if((_dUrsaff * PERCENT) < MIN_URSAFF || (_dUrsaff * PERCENT) > MAX_URSAFF)
        {
            _bCorrectDatas = false;
        }

        if((_dVl * PERCENT) < MIN_VL || (_dVl * PERCENT) > MAX_VL)
        {
            _bCorrectDatas = false;
        }

        if((_dTaxes * PERCENT) < MIN_TAXE_RATE || (_dTaxes * PERCENT) > MAX_TAXE_RATE)
        {
            _bCorrectDatas = false;
        }

        if(_u32MaxAE < MIN_MAX_AE)
        {
            _bCorrectDatas = false;
        }

        // Popup if it is incorrect
        if(!_bCorrectDatas)
        {
            QMessageBox::warning(this, TEXT_WRONG_DATA, TEXT_WRONG_DATA_LONG);
            return;
        }

        // Save all the values
        poMDUserInfos->setValue(E_MD_ATTR_USER_INFOS_TJM, _u16TJM);
        poMDUserInfos->setValue(E_MD_ATTR_USER_INFOS_URSAFF, _dUrsaff);
        poMDUserInfos->setValue(E_MD_ATTR_USER_INFOS_VL, _dVl);
        poMDUserInfos->setValue(E_MD_ATTR_USER_INFOS_TAXES_RATE, _dTaxes);
        poMDUserInfos->setValue(E_MD_ATTR_USER_INFOS_COSTS, _dCosts);
        poMDUserInfos->setValue(E_MD_ATTR_USER_INFOS_MAX_AE, _u32MaxAE);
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
    poMDBill->getValue(E_MD_ATTR_BILL_NAME, &_u8BillChoice);

    // Set the correct index
    _qBillComboBox->setCurrentIndex(_u8BillChoice);

    // User has accepted the popup to save the data
    QObject::connect(_qSaveButton, &QPushButton::released, [&]()
    {
        uint32_t _u32BillNumber = DEFAULT_BILL_NUMBER;
        // Save the choice
        poMDBill->setValue(E_MD_ATTR_BILL_NAME, (uint8_t)_qBillComboBox->currentIndex());
        // Set visible according to user choice
        if((uint8_t)_qBillComboBox->currentIndex() == BILL_NAME_MONTH_YEAR)
        {
            pUI->billName_label->setVisible(false);
            pUI->billName_lineEdit->setVisible(false);
        }
        else
        { // If visible, set the number of the bill into the line edit
            pUI->billName_label->setVisible(true);
            pUI->billName_lineEdit->setVisible(true);
            poMDBill->getValue(E_MD_ATTR_BILL_NUMBER, &_u32BillNumber);
            pUI->billName_lineEdit->setText(QString::number(_u32BillNumber));
        }
        popup.close();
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
    _dTaxeRate = Driver_SQL::getMaxTaxeRateForYear(_qTaxeComboBox->currentText().toInt()) * PERCENT;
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
            _dTaxeRate = _qLineEditTaxeRate->text().toDouble() / PERCENT;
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
