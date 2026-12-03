 /*!************************************************************************************************
* \file         mgt_modeldata.cpp
* \brief        
* \author       JFI - Imhotep_Creation
* \date         2021-02-17
* \version      v3
* \note			JFI -V3-  Add Assert if model data equal to NULL
* 						 Add getModelDataExtDevice specific for Multi external device
***************************************************************************************************/

/************* Includes **************/
#include "mgt_modeldata.hpp"

/************* Static attributes **************/
AbsModelData * Mgt_ModelData::poModelData[MODELDATA_NB];
bool Mgt_ModelData::bReady;

/************* Constructor/destuctor **************/
Mgt_ModelData::Mgt_ModelData()
{
    bReady = false;
}

/************* Public Methods **************/
int8_t Mgt_ModelData::getModelData(uint16_t _u16AttrOffset)
{
	uint16_t _u16Offset = 0;

    for(uint8_t _u8I = 0; _u8I < MODELDATA_NB; _u8I++)
    {
        if(Mgt_ModelData::poModelData[_u8I] != NULL)
        {
            _u16Offset = Mgt_ModelData::poModelData[_u8I]->getOffset();

            // Check if the attributes fits between offset min and max of each modeldata
            if(_u16AttrOffset >= _u16Offset && _u16AttrOffset < (_u16Offset + Mgt_ModelData::poModelData[_u8I]->getSize()))
            {
                return _u8I;
            }
        }
    }

	return ERR_MODELDATA;
}


AbsModelData *Mgt_ModelData::getPtModelData(uint8_t _u8Model)
{
    if(poModelData[_u8Model] == NULL)
    {
        Q_ASSERT(false);
    	return NULL;
    }

    return poModelData[_u8Model];
}

AbsModelData *Mgt_ModelData::getPtModelData(uint8_t _u8Model, uint16_t _u16Index)
{
    if(poModelData[_u8Model] == NULL)
    {
        Q_ASSERT(false);
		return NULL;
	}

    if(poModelData[_u8Model]->getSize() <= (_u16Index - poModelData[_u8Model]->getOffset()))
    {
        Q_ASSERT(false);
    	return NULL;
    }

    return poModelData[_u8Model];
}

bool Mgt_ModelData::getReady(void)
{
	return bReady;
}

 void Mgt_ModelData::setReady(bool _bStatus)
{
    bReady = _bStatus;
}
/************* Private Methods **************/
