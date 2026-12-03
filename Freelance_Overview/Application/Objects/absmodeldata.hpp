 /*!************************************************************************************************
* \file         absmodeldata.hpp
* \brief        
* \author       JFI - Imhotep_Creation
* \date         2020-02-26
* \version      v1
***************************************************************************************************/

#ifndef ABSMODELDATA_HPP
#define ABSMODELDATA_HPP

/************* Includes **************/
#include <mutex>
#include <QVariant>

/************* Defines **************/
#define TAKE_MUTEX() (xImodelMutex.try_lock())
#define GIVE_MUTEX() (xImodelMutex.unlock())

/************* Enum, Struct **************/

/*
* @union Attributes information for every ModelDatas
*/
typedef union
{
 struct
    {
        uint8_t type:4; ///< TeModelDatasType => mandatory to set for each attribute
        uint8_t reserved:4; /**< This part is not used yet */
    }bit;
 uint8_t u8AttrInfos;
}TuAttrInfos;

/**
 * The data type used
 */
typedef enum
{
    E_MD_TYPE_NONE, /**< Type unknown*/
    E_MD_TYPE_DOUBLE, /**< Type Double */
    E_MD_TYPE_UINT32, /**< Type unsigned integer */
    E_MD_TYPE_INT32,/**< Type integer */
    E_MD_TYPE_UINT16, /**< Type integer */
    E_MD_TYPE_INT16, /**< Type integer */
    E_MD_TYPE_UINT8, /**< Type integer */
    E_MD_TYPE_INT8, /**< Type integer */
    E_MD_TYPE_BOOL, /**< Type boolean */
    E_MD_TYPE_QSTRING, /**< Type QString */
    E_MD_TYPE_OBJECT, /**< Object type like struct */
    E_MD_TYPE_NB,
}TeModelDatasType;

/** Class */
class AbsModelData
{
public:
/************* Constructor/destuctor **************/
    virtual ~AbsModelData() {};
/************* Methods **************/
    void enableProtection(void);
    void disableProtection(void);
    /**
     * @brief Set the Value to the attribute
     *
     * @param _u16Index the index matches to the attributes
     * @param _pvData : The value
     * @param _bSave : If the data must be save or not (Save by default)
     */
    void setValue(uint16_t _u16Index, const QVariant& _vValue);
    void getValue(uint16_t _u16Index, void * _pResult);
    void getQString(uint16_t _u16Index, QString * _qsResult);
    void factoryReset(void);
    void factoryReset(uint16_t _u16Index);
    virtual uint8_t getType(uint16_t _u16Index);
    virtual uint8_t getSize(void);
    virtual uint16_t getOffset(void);
    virtual void setInfos(void) = 0;

protected:
/************* Methods **************/
    void init(void);
    virtual void _setValue(uint16_t _u16Index, const QVariant& _vValue) = 0;
    virtual void _getValue(uint16_t _u16Index, void *_pResult) = 0;
    virtual void _getQString(uint16_t _u16Index, QString * _qsResult) = 0;
    virtual void _factoryReset(uint16_t _u16Index) {(void)_u16Index;return;}

/************* Attributes **************/
    bool bProtected;
    TuAttrInfos * puAttrInfos;
    uint16_t u16Offset;
    uint8_t u8Size;

private:
    /************* Attributes **************/
    std::mutex xImodelMutex;

};

#endif // ABSMODELDATA_HPP
