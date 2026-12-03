/*!************************************************************************************************
* \file         absmodeldata.cpp
* \brief        
* \author       JFI - Imhotep_Creation
* \date         2020-02-26
* \version      v1
***************************************************************************************************/

/************* Includes **************/
#include "absmodeldata.hpp"
#include <QtGlobal>

/************* Public Methods **************/
void AbsModelData::init(void)
{
    bProtected = false;
}

void AbsModelData::enableProtection(void)
{
    bProtected = true;
}

void AbsModelData::disableProtection(void)
{
    bProtected = false;
}

void AbsModelData::setValue(uint16_t _u16Index, const QVariant& _vValue)
{
    // Take the mutex to protect the value
    if(bProtected)
    {
        if(TAKE_MUTEX() != true)
        {
            Q_ASSERT(false);
        }
    }

    // Set the values according to their ModelDatas
    _setValue(_u16Index, _vValue);

    // Give the mutex to free the value for others users
    if(bProtected)
    {
        GIVE_MUTEX();
    }
}

void AbsModelData::getValue(uint16_t _u16Index, void *_pResult)
{
    if(bProtected)
    {
        if(TAKE_MUTEX() != true)
        {
            Q_ASSERT(false);
        }
    }

    _getValue(_u16Index, _pResult);

    if(bProtected)
    {
        GIVE_MUTEX();
    }
}

void AbsModelData::getQString(uint16_t _u16Index, QString * _qsResult)
{
    if(bProtected)
    {
        if(TAKE_MUTEX() != true)
        {
            Q_ASSERT(false);
        }
    }

    _getQString(_u16Index, _qsResult);

    if(bProtected)
    {
        GIVE_MUTEX();
    }
}

void AbsModelData::factoryReset(void)
{  
    if(bProtected)
    {
        if(TAKE_MUTEX() != true)
        {
            Q_ASSERT(false);
        }
    }
    
    for(uint16_t _u16I = u16Offset; _u16I < (u8Size + u16Offset); _u16I++)
    {
        _factoryReset(_u16I);
    }
    
    if(bProtected)
    {
        GIVE_MUTEX();
    }
}

void AbsModelData::factoryReset(uint16_t _u16Index)
{
    if(bProtected)
    {
        if(TAKE_MUTEX() != true)
        {
            Q_ASSERT(false);
        }
    }
    
    _factoryReset(_u16Index);

    if(bProtected)
    {
        GIVE_MUTEX();
    }
}

uint8_t AbsModelData::getType(uint16_t _u16Index)
{
    assert(&puAttrInfos[_u16Index - u16Offset] != NULL);

    return puAttrInfos[_u16Index - u16Offset].bit.type;
}

uint8_t AbsModelData::getSize(void)
{
	return u8Size;
}

uint16_t AbsModelData::getOffset(void)
{
    return u16Offset;
}

/************* Private Methods **************/
