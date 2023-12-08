#include "md_user_infos.h"
#include <QSettings>
#include <QDir>

uint16_t MD_User_Infos::u16TJM;
double MD_User_Infos::dUrsaff;
double MD_User_Infos::dVl;
double MD_User_Infos::dTaxeRate;
uint16_t MD_User_Infos::u16Costs;
uint32_t MD_User_Infos::u32MaxAE;
bool MD_User_Infos::bIsTVA;
QString MD_User_Infos::sFolderPath;

MD_User_Infos::MD_User_Infos()
{
    u16TJM = DEFAULT_TJM;
    dUrsaff = DEFAULT_URSAFF;
    dVl = DEFAULT_VL;
    dTaxeRate = DEFAULT_TAXES;
    u16Costs = DEFAULT_COSTS;
    u32MaxAE = DEFAULT_MAX_AE;
    bIsTVA = DEFAULT_TVA;
    sFolderPath = QDir::homePath();
}

MD_User_Infos::~MD_User_Infos()
{

}

void MD_User_Infos::init(void)
{
    QSettings settings("Alek's", "helpAE");
    QVariant _vValue;

    if (settings.contains(QString::number(E_MD_ATTR_USER_INFOS_TJM)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_USER_INFOS_TJM), DEFAULT_TJM);
        u16TJM = _vValue.value<uint16_t>();
    }

    if (settings.contains(QString::number(E_MD_ATTR_USER_INFOS_URSAFF)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_USER_INFOS_URSAFF), DEFAULT_URSAFF);
        dUrsaff = _vValue.value<double>();
    }

    if (settings.contains(QString::number(E_MD_ATTR_USER_INFOS_VL)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_USER_INFOS_VL), DEFAULT_VL);
        dVl = _vValue.value<double>();
    }

    if (settings.contains(QString::number(E_MD_ATTR_USER_INFOS_TAXES_RATE)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_USER_INFOS_TAXES_RATE), DEFAULT_TAXES);
        dTaxeRate = _vValue.value<double>();
    }

    if (settings.contains(QString::number(E_MD_ATTR_USER_INFOS_COSTS)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_USER_INFOS_COSTS), DEFAULT_COSTS);
        u16Costs = _vValue.value<uint16_t>();
    }

    if (settings.contains(QString::number(E_MD_ATTR_USER_INFOS_MAX_AE)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_USER_INFOS_MAX_AE), DEFAULT_MAX_AE);
        u32MaxAE = _vValue.value<uint32_t>();
    }

    if (settings.contains(QString::number(E_MD_ATTR_USER_INFOS_TVA)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_USER_INFOS_TVA), DEFAULT_TVA);
        bIsTVA = _vValue.value<bool>();
    }

    if (settings.contains(QString::number(E_MD_ATTR_USER_INFOS_FOLDER_PATH)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_USER_INFOS_FOLDER_PATH), QDir::homePath()).toString();
        sFolderPath = _vValue.value<QString>();

        QDir _qDir(sFolderPath);

        // Verify is the folder exists
        if (!_qDir.exists())
        {
            // Use the default folder if it does not exist
            sFolderPath = QDir::homePath();
        }
    }
}

bool MD_User_Infos::setValue(uint16_t _u16Attr, const QVariant& _vValue)
{
    bool _bResult = true;
    QSettings settings("Alek's", "helpAE");

    switch(_u16Attr)
    {
    case E_MD_ATTR_USER_INFOS_TJM:
        u16TJM = _vValue.value<uint16_t>();
        break;
    case E_MD_ATTR_USER_INFOS_URSAFF:
        dUrsaff = _vValue.value<double>();
        break;
    case E_MD_ATTR_USER_INFOS_VL:
        dVl = _vValue.value<double>();
        break;
    case E_MD_ATTR_USER_INFOS_TAXES_RATE:
        dTaxeRate = _vValue.value<double>();
        break;
    case E_MD_ATTR_USER_INFOS_COSTS:
        u16Costs = _vValue.value<uint16_t>();
        break;
    case E_MD_ATTR_USER_INFOS_MAX_AE:
        u32MaxAE = _vValue.value<uint32_t>();
        break;
    case E_MD_ATTR_USER_INFOS_TVA:
        bIsTVA = _vValue.value<bool>();
        break;
    case E_MD_ATTR_USER_INFOS_FOLDER_PATH:
        sFolderPath = _vValue.value<QString>();
        break;
    default:
        _bResult = false;
        break;
    }

    // Save the attribute only if it exists
    if(_bResult)
    {
        settings.setValue(QString::number(_u16Attr), _vValue);
    }

    return _bResult;
}

bool MD_User_Infos::getValue(uint16_t _u16Attr, void * _vValue)
{
    bool _bResult = true;

    switch(_u16Attr)
    {
    case E_MD_ATTR_USER_INFOS_TJM:
        *((uint16_t *)_vValue) = u16TJM;
        break;
    case E_MD_ATTR_USER_INFOS_URSAFF:
        *((double*)_vValue) = dUrsaff;
        break;
    case E_MD_ATTR_USER_INFOS_VL:
        *((double*)_vValue) = dVl;
        break;
    case E_MD_ATTR_USER_INFOS_TAXES_RATE:
        *((double*)_vValue) = dTaxeRate;
        break;
    case E_MD_ATTR_USER_INFOS_COSTS:
        *((uint16_t *)_vValue) = u16Costs;
        break;
    case E_MD_ATTR_USER_INFOS_MAX_AE:
        *((uint32_t *)_vValue) = u32MaxAE;
        break;
    case E_MD_ATTR_USER_INFOS_TVA:
        *((bool *)_vValue) = bIsTVA;
        break;
    case E_MD_ATTR_USER_INFOS_FOLDER_PATH:
    default:
        _bResult = false;
        break;
    }

    return _bResult;
}

QString MD_User_Infos::getFolderPath(void)
{
    return sFolderPath;
}
