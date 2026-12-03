#ifndef MD_BILL_H
#define MD_BILL_H

#include <stdint.h>
#include <QString>
#include "absmodeldata.hpp"

/****** Constants *******/
constexpr uint16_t MD_BILL_OFFSET = 0x20;      /**< First attribute index, after the user information ones */
constexpr uint8_t BILL_TERM_MONTH = 0;         /**< Payment term: end of next month */
constexpr uint8_t BILL_TERM_DATE_CHOICE = 1;   /**< Payment term: date chosen by the user */
constexpr uint8_t BILL_NAME_MONTH_YEAR = 0;    /**< Invoice named after its month and year */
constexpr uint8_t BILL_NAME_NUMBER = 1;        /**< Invoice named with an incremented number */
constexpr uint32_t DEFAULT_BILL_NUMBER = 1;    /**< First invoice number */
/****** Enum *******/
typedef enum
{
    E_MD_ATTR_BILL_TERM_CHOICE = MD_BILL_OFFSET,
    E_MD_ATTR_BILL_NAME,
    E_MD_ATTR_BILL_NUMBER,
    /**< Max value of ATTR, do not touch */
    E_MD_ATTR_BILL_NB
}E_MD_ATTR_BILL;

class MD_Bill : public AbsModelData
{
public:
    /****** Constructor *******/
    MD_Bill();
    virtual ~MD_Bill();

    /**
     * @brief Load the saved invoice settings
     */
    void init(void);
    /**
     * @brief Save an invoice setting
     * @param _u16Index : Attribute to save, see @E_MD_ATTR_BILL
     * @param _vValue : Value to save
     */
    virtual void _setValue(uint16_t _u16Index, const QVariant& _vValue);
    /**
     * @brief Read an invoice setting
     * @param _u16Index : Attribute to read, see @E_MD_ATTR_BILL
     * @param _pResult : Receives the value, must point to the attribute's type
     */
    virtual void _getValue(uint16_t _u16Index, void * _pResult);
    /**
     * @brief Reset an invoice setting to its default value
     * @param _u16Index : Attribute to reset, see @E_MD_ATTR_BILL
     */
    virtual void _factoryReset(uint16_t _u16Index);
    /**
     * @brief Describe the type of every attribute
     */
    virtual void setInfos(void);
    /**
     * @brief Unused: the invoice settings have no text attribute
     * @param _u16Index : Attribute to read
     * @param _qsResult : Left unchanged
     */
    virtual void _getQString(uint16_t _u16Index, QString * _qsResult);

private:
    /* Attributes */
    uint8_t u8BillTermChoice; /**< Bill choice term from the user */
    uint8_t u8BillName; /**< Name of the bill */
    uint32_t u32BillNumber; /**< Bill number */
    TuAttrInfos uInfos[E_MD_ATTR_BILL_NB - MD_BILL_OFFSET]; /**< Type of every attribute */
};

#endif // MD_BILL_H
