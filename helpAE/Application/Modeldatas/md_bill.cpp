#include "md_bill.h"
#include <QSettings>

uint8_t MD_Bill::u8BillTermChoice;
uint8_t MD_Bill::u8BillName;
uint32_t MD_Bill::u32BillNumber;

MD_Bill::MD_Bill()
{
    u8BillTermChoice = BILL_TERM_MONTH;
    u8BillName = BILL_NAME_MONTH_YEAR;
    u32BillNumber = DEFAULT_BILL_NUMBER;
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

bool MD_Bill::setValue(uint16_t _u16Attr, const QVariant& _vValue)
{
    bool _bResult = true;
    QSettings settings("Alek's", "helpAE");

    switch(_u16Attr)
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
        settings.setValue(QString::number(_u16Attr), _vValue);
    }

    return _bResult;
}

bool MD_Bill::getValue(uint16_t _u16Attr, void * _vValue)
{
    bool _bResult = true;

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
        _bResult = false;
        break;
    }

    return _bResult;
}
