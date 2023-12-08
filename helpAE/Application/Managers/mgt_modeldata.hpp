/*!************************************************************************************************
* \file         mgt_modeldata.hpp
* \brief        
* \author       JFI - Imhotep_Creation
* \date         2020-02-26
* \version      v2
***************************************************************************************************/

#ifndef MGT_MODELDATA_HPP
#define MGT_MODELDATA_HPP

/************* Includes **************/
#include "absmodeldata.hpp"
#include "md_user_infos.h"
#include "md_bill.h"

/************* Defines **************/
#define MD_MAX_ATTR_NB (MD_BILL_OFFSET + MD_OFFSET)
#define MD_OFFSET (0x20)

#define SET_MD(model,index,value) Mgt_ModelData::getPtModelData(model,index)->setValue(index,value) // Mgt_ModelData::poModelData[model]->setValue(index,value)
#define GET_MD(model,index,value) Mgt_ModelData::getPtModelData(model,index)->getValue(index,value)
#define GET_MD_QSTRING(model,index,value) Mgt_ModelData::getPtModelData(model,index)->getQString(index,value)
#define PT_MD(model) Mgt_ModelData::getPtModelData(model)

/************* Enum, Struct **************/
typedef enum
{
	ERR_MODELDATA = -1,
    MODELDATA_USER_INFOS = 0,   /**< MD_User_Infos = 0x00 */
    MODELDATA_BILL,             /**< MD_Bill = 0x20 */
    MODELDATA_NB
}Te_ListModelData;

/************* Class **************/
class Mgt_ModelData
{
public:
/************* Constructor/destuctor **************/
    Mgt_ModelData();

/************* Methods **************/
    static AbsModelData * poModelData[MODELDATA_NB];
    /**
	 * @brief Get the ModelData of the attributes in parameter
     * @param _i16Input : Attribute offset
     * @return ModelData index
	 */
    static int8_t getModelData(uint16_t _u16Input);

    static AbsModelData * getPtModelData(uint8_t _u8Model);
    static AbsModelData * getPtModelData(uint8_t _u8Model, uint16_t _u16Index);

    /**
     * @brief Set or get the ready status of the Modeldatas
     */
    static bool getReady(void);
    static void setReady(bool _bStatus);

private:
    /************* Methods **************/

    /************* Attributes **************/
    static bool bReady; /** Checks if the product has initialized MD and linked list for backup **/
};



#endif // template_HPP
