#ifndef MD_BILL_H
#define MD_BILL_H

#include <stdint.h>
#include <QString>

/****** Defines *******/
#define MD_BILL_OFFSET (0x20)
#define BILL_TERM_MONTH (0)
#define BILL_TERM_DATE_CHOICE (1)
#define BILL_NAME_MONTH_YEAR (0)
#define BILL_NAME_NUMBER (1)
#define DEFAULT_BILL_NUMBER (1)
/****** Enum *******/
typedef enum
{
    E_MD_ATTR_BILL_TERM_CHOICE = MD_BILL_OFFSET,
    E_MD_ATTR_BILL_NAME,
    E_MD_ATTR_BILL_NUMBER,
    /**< Max value of ATTR, do not touch */
    E_MD_ATTR_BILL_NB
}E_MD_ATTR_BILL;

class MD_Bill
{
public:
    /****** Constructor *******/
    MD_Bill();
    ~MD_Bill();

    /**
     * @brief Initialisation of the modeldata
     */
    void init(void);
    /**
     * @brief Get all bill datas (URSAFF, VL, costs etc..) to save it
     * @details It is used later for bill pdf
     * @param _u16Attr : Index of the attribute
     * @param _vValue : Value of the attribute to save
    */
    static bool setValue(uint16_t _u16Attr, const QVariant& _vValue);
    /**
     * @brief Get all user datas saved
     * @details It is used later for Excel + calculation
     * @param _u16Attr : Index of the attribute
     * @param _vValue : Value of the attribute to load
    */
    static bool getValue(uint16_t _u16Attr, void * _vValue);

private:
    static uint8_t u8BillTermChoice; /**< Bill choice term from the user */
    static uint8_t u8BillName; /**< Name of the bill */
    static uint32_t u32BillNumber; /**< Bill number */
};

#endif // MD_BILL_H
