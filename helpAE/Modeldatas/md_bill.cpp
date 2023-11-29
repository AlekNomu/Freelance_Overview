#include "md_bill.h"
#include <QSettings>
#include <QDir>

MD_Bill::MD_Bill()
{

}

MD_Bill::~MD_Bill()
{

}

void MD_Bill::saveBillData(QString _sName, const QVariant& _vValue)
{
    QSettings settings("Alek's", "helpAE");
    settings.setValue(_sName, _vValue);
}

bool MD_Bill::loadBillData(QString _sName,  QVariant& _vValue)
{
    QSettings settings("Alek's", "helpAE");

    if (settings.contains(_sName))
    {
        _vValue = settings.value(_sName);
        return true;
    }

    return false;
}
