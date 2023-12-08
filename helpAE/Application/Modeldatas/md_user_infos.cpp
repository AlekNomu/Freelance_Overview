#include "md_user_infos.h"
#include <QSettings>
#include <QDir>

MD_User_Infos::MD_User_Infos()
{
    puAttrInfos = uInfos;
    u16Offset = MD_USER_INFOS_OFFSET;
    u8Size = E_MD_ATTR_USER_INFOS_NB - MD_USER_INFOS_OFFSET;

    setInfos();

    for(uint16_t _u16I = u16Offset; _u16I < (u16Offset + u8Size) ; _u16I++)
    {
        _factoryReset(_u16I);
    }

    init();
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

void MD_User_Infos::_setValue(uint16_t _u16Index, const QVariant& _vValue)
{
    bool _bResult = true;
    QSettings settings("Alek's", "helpAE");

    switch(_u16Index)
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
        settings.setValue(QString::number(_u16Index), _vValue);
    }
}

void MD_User_Infos::_getValue(uint16_t _u16Index, void * _pResult)
{
    switch(_u16Index)
    {
    case E_MD_ATTR_USER_INFOS_TJM:
        *((uint16_t *)_pResult) = u16TJM;
        break;
    case E_MD_ATTR_USER_INFOS_URSAFF:
        *((double*)_pResult) = dUrsaff;
        break;
    case E_MD_ATTR_USER_INFOS_VL:
        *((double*)_pResult) = dVl;
        break;
    case E_MD_ATTR_USER_INFOS_TAXES_RATE:
        *((double*)_pResult) = dTaxeRate;
        break;
    case E_MD_ATTR_USER_INFOS_COSTS:
        *((uint16_t *)_pResult) = u16Costs;
        break;
    case E_MD_ATTR_USER_INFOS_MAX_AE:
        *((uint32_t *)_pResult) = u32MaxAE;
        break;
    case E_MD_ATTR_USER_INFOS_TVA:
        *((bool *)_pResult) = bIsTVA;
        break;
    case E_MD_ATTR_USER_INFOS_FOLDER_PATH:
    default:
        break;
    }
}

void MD_User_Infos::_getQString(uint16_t _u16Index, QString * _qsResult)
{
    switch(_u16Index)
    {
    case E_MD_ATTR_USER_INFOS_FOLDER_PATH:
        *_qsResult = sFolderPath;
        break;
    default:
        break;
    }
}

void MD_User_Infos::_factoryReset(uint16_t _u16Index)
{
    switch (_u16Index)
    {
    case E_MD_ATTR_USER_INFOS_TJM:
        u16TJM = DEFAULT_TJM;
        break;
    case E_MD_ATTR_USER_INFOS_URSAFF:
        dUrsaff = DEFAULT_URSAFF;
        break;
    case E_MD_ATTR_USER_INFOS_VL:
        dVl = DEFAULT_VL;
        break;
    case E_MD_ATTR_USER_INFOS_TAXES_RATE:
        dTaxeRate = DEFAULT_TAXES;
        break;
    case E_MD_ATTR_USER_INFOS_COSTS:
        u16Costs = DEFAULT_COSTS;
        break;
    case E_MD_ATTR_USER_INFOS_MAX_AE:
        u32MaxAE = DEFAULT_MAX_AE;
        break;
    case E_MD_ATTR_USER_INFOS_TVA:
        bIsTVA = DEFAULT_TVA;
        break;
    case E_MD_ATTR_USER_INFOS_FOLDER_PATH:
        sFolderPath = QDir::homePath();
        break;
    default:
        break;
    }
}

void MD_User_Infos::setInfos(void)
{
    // Set every bits to false
    for(uint8_t _u8I = 0; _u8I < u8Size; _u8I++)
    {
        uInfos[_u8I].u8AttrInfos = 0;
    }

    uInfos[E_MD_ATTR_USER_INFOS_TJM - u16Offset].bit.type = E_MD_TYPE_UINT16;
    uInfos[E_MD_ATTR_USER_INFOS_URSAFF - u16Offset].bit.type = E_MD_TYPE_DOUBLE;
    uInfos[E_MD_ATTR_USER_INFOS_VL - u16Offset].bit.type = E_MD_TYPE_DOUBLE;
    uInfos[E_MD_ATTR_USER_INFOS_TAXES_RATE - u16Offset].bit.type = E_MD_TYPE_DOUBLE;
    uInfos[E_MD_ATTR_USER_INFOS_COSTS - u16Offset].bit.type = E_MD_TYPE_UINT16;
    uInfos[E_MD_ATTR_USER_INFOS_MAX_AE - u16Offset].bit.type = E_MD_TYPE_UINT32;
    uInfos[E_MD_ATTR_USER_INFOS_TVA - u16Offset].bit.type = E_MD_TYPE_BOOL;
    uInfos[E_MD_ATTR_USER_INFOS_FOLDER_PATH - u16Offset].bit.type = E_MD_TYPE_QSTRING;
}
