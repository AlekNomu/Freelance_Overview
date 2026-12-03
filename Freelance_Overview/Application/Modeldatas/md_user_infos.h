#ifndef MD_USER_INFOS_H
#define MD_USER_INFOS_H

#include <stdint.h>
#include <QString>
#include "absmodeldata.hpp"

/****** Defines *******/
#define MD_USER_INFOS_OFFSET (0)
#define DEFAULT_TJM (400)
#define DEFAULT_URSAFF (0.213)
#define DEFAULT_VL (0.022)
#define DEFAULT_TAXES (0.195)
#define DEFAULT_COSTS (50)
#define DEFAULT_MAX_AE (83600)
#define DEFAULT_TVA (false)
#define MIN_URSAFF (0)
#define MIN_VL (0)
#define MIN_TAXE_RATE (0)
#define MAX_URSAFF (100)
#define MAX_VL (100)
#define MAX_TAXE_RATE (100)
#define MIN_MAX_AE (6000)
/****** Enum *******/
typedef enum
{
    E_MD_ATTR_USER_INFOS_TJM = 0,
    E_MD_ATTR_USER_INFOS_URSAFF,
    E_MD_ATTR_USER_INFOS_VL,
    E_MD_ATTR_USER_INFOS_TAXES_RATE,
    E_MD_ATTR_USER_INFOS_COSTS,
    E_MD_ATTR_USER_INFOS_MAX_AE,
    E_MD_ATTR_USER_INFOS_TVA,
    E_MD_ATTR_USER_INFOS_FOLDER_PATH,
    /**< Max value of ATTR, do not touch */
    E_MD_ATTR_USER_INFOS_NB
}E_MD_ATTR_USER_INFOS;

class MD_User_Infos : public AbsModelData
{
public:
    /****** Constructor *******/
    MD_User_Infos();
    ~MD_User_Infos();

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
    virtual void _setValue(uint16_t _u16Index, const QVariant& _vValue);
    /**
     * @brief Get all user datas saved
     * @details It is used later for Excel + calculation
     * @param _u16Attr : Index of the attribute
     * @param _vValue : Value of the attribute to load
    */
    virtual void _getValue(uint16_t _u16Index, void * _pResult);
    /**
     * @brief Get the value of QString
     * @details Do this methode for QString because we can't return QString in void *
     * @param _u16Attr : Index of the attribute
     * @param _qsResult : Value of the attribute to load
    */
    virtual void _getQString(uint16_t _u16Index, QString * _qsResult);

    virtual void _factoryReset(uint16_t _u16Index);
    virtual void setInfos(void);
private:
    /* Attributes */
    uint16_t u16TJM; /**< Your daily income for a work day */
    double dUrsaff; /**< Ursaff tax rate */
    double dVl; /**< Your rate of final taxes */
    double dTaxeRate; /**< Your rate of taxes */
    double dCosts; /**< Costs of your company for a month */
    uint32_t u32MaxAE; /**< Maximum money you can earn */
    bool bIsTVA; /**< True if the TVA is activated */
    QString sFolderPath; /**< Folder path for billing or overview files */
    TuAttrInfos uInfos[E_MD_ATTR_USER_INFOS_NB - MD_USER_INFOS_OFFSET];
};

#endif // MD_USER_INFOS_H
