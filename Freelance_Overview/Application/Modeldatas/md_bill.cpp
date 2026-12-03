#include "md_bill.h"
#include <QSettings>

MD_Bill::MD_Bill()
{
    puAttrInfos = uInfos;
    u16Offset = MD_BILL_OFFSET;
    u8Size = E_MD_ATTR_BILL_NB - MD_BILL_OFFSET;

    setInfos();

    for(uint16_t _u16I = u16Offset; _u16I < (u16Offset + u8Size) ; _u16I++)
    {
        _factoryReset(_u16I);
    }

    init();
}

MD_Bill::~MD_Bill()
{

}

void MD_Bill::init(void)
{
    QSettings settings("Alek's", "helpAE");
    QVariant _vValue;

    if (settings.contains(QString::number(E_MD_ATTR_BILL_TERM_CHOICE)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_BILL_TERM_CHOICE), BILL_TERM_MONTH);
        u8BillTermChoice = _vValue.value<uint8_t>();
    }

    if (settings.contains(QString::number(E_MD_ATTR_BILL_NAME)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_BILL_NAME), BILL_NAME_MONTH_YEAR);
        u8BillName = _vValue.value<uint8_t>();
    }

    if (settings.contains(QString::number(E_MD_ATTR_BILL_NUMBER)))
    {
        _vValue = settings.value(QString::number(E_MD_ATTR_BILL_NUMBER), DEFAULT_BILL_NUMBER);
        u32BillNumber = _vValue.value<uint32_t>();
    }
}

void MD_Bill::_setValue(uint16_t _u16Index, const QVariant& _vValue)
{
    bool _bResult = true;
    QSettings settings("Alek's", "helpAE");

    switch(_u16Index)
    {
    case E_MD_ATTR_BILL_TERM_CHOICE:
        u8BillTermChoice = _vValue.value<uint8_t>();
        break;
    case E_MD_ATTR_BILL_NAME:
        u8BillName = _vValue.value<uint8_t>();
        break;
    case E_MD_ATTR_BILL_NUMBER:
        u32BillNumber = _vValue.value<uint32_t>();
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

void MD_Bill::_getValue(uint16_t _u16Attr, void * _vValue)
{
    switch(_u16Attr)
    {
    case E_MD_ATTR_BILL_TERM_CHOICE:
        *((uint8_t *)_vValue) = u8BillTermChoice;
        break;
    case E_MD_ATTR_BILL_NAME:
        *((uint8_t*)_vValue) = u8BillName;
        break;
    case E_MD_ATTR_BILL_NUMBER:
        *((uint32_t*)_vValue) = u32BillNumber;
        break;
    default:
        break;
    }
}

void MD_Bill::_getQString(uint16_t _u16Index, QString * _qsResult)
{
    switch(_u16Index)
    {
    default:
        break;
    }
}

void MD_Bill::_factoryReset(uint16_t _u16Index)
{
    switch (_u16Index)
    {
    case E_MD_ATTR_BILL_TERM_CHOICE:
        u8BillTermChoice = BILL_TERM_MONTH;
        break;
    case E_MD_ATTR_BILL_NAME:
        u8BillName = BILL_NAME_MONTH_YEAR;
        break;
    case E_MD_ATTR_BILL_NUMBER:
        u32BillNumber = DEFAULT_BILL_NUMBER;
        break;
    default:
        break;
    }
}

void MD_Bill::setInfos(void)
{
    // Set every bits to false
    for(uint8_t _u8I = 0; _u8I < u8Size; _u8I++)
    {
        uInfos[_u8I].u8AttrInfos = 0;
    }

    uInfos[E_MD_ATTR_BILL_TERM_CHOICE - u16Offset].bit.type = E_MD_TYPE_UINT8;
    uInfos[E_MD_ATTR_BILL_NAME - u16Offset].bit.type = E_MD_TYPE_UINT8;
    uInfos[E_MD_ATTR_BILL_NUMBER - u16Offset].bit.type = E_MD_TYPE_UINT32;
}
