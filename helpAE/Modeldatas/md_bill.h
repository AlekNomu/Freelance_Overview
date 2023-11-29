#ifndef MD_BILL_H
#define MD_BILL_H

#include <stdint.h>
#include <stdio.h>
#include <QString>

/****** Defines *******/

/****** Enum *******/

class MD_Bill
{
public:
    /****** Constructor *******/
    MD_Bill();
    ~MD_Bill();

    /*
     * @brief Get all bill datas (name of the bill, delays) to save it
     * @details It is used later for Word + calculation
     * @param _sName : Name of the attribute
     * @param _vValue : Value of the attribute to save
    */
    static void saveBillData(QString _sName, const QVariant& _vValue);
    /*
     * @brief Get all bill datas saved
     * @details It is used later for Word + calculation
     * @param _sName : Name of the attribute
     * @param _vValue : Value of the attribute to load
    */
    static bool loadBillData(QString _sName,  QVariant& _vValue);
private:

};

#endif // MD_BILL_H
