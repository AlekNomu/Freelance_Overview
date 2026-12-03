#ifndef MD_USER_INFOS_H
#define MD_USER_INFOS_H

#include <stdint.h>
#include <QString>
#include "absmodeldata.hpp"

/****** Constants *******/
constexpr uint16_t MD_USER_INFOS_OFFSET = 0;
constexpr uint16_t DEFAULT_TJM = 400;        /**< Daily rate (€) */
constexpr double DEFAULT_URSAFF = 0.213;     /**< URSSAF rate */
constexpr double DEFAULT_VL = 0.022;         /**< "Versement libératoire" rate */
constexpr double DEFAULT_TAXES = 0.195;      /**< Standard income tax rate */
constexpr double DEFAULT_COSTS = 50;         /**< Monthly costs (€) */
constexpr uint32_t DEFAULT_MAX_AE = 83600;   /**< 2026 micro-entreprise revenue cap for services (€) */
constexpr bool DEFAULT_TVA = false;
constexpr double MIN_URSAFF = 0;             /**< Minimum URSSAF rate (%) */
constexpr double MIN_VL = 0;                 /**< Minimum "versement libératoire" rate (%) */
constexpr double MIN_TAXE_RATE = 0;          /**< Minimum income tax rate (%) */
constexpr double MAX_URSAFF = 100;           /**< Maximum URSSAF rate (%) */
constexpr double MAX_VL = 100;               /**< Maximum "versement libératoire" rate (%) */
constexpr double MAX_TAXE_RATE = 100;        /**< Maximum income tax rate (%) */
constexpr uint32_t MIN_MAX_AE = 6000;        /**< Lowest revenue cap accepted (€) */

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
     * @brief Load the saved user information
     */
    void init(void);
    /**
     * @brief Save a user information
     * @param _u16Index : Attribute to save, see @E_MD_ATTR_USER_INFOS
     * @param _vValue : Value to save
     */
    virtual void _setValue(uint16_t _u16Index, const QVariant& _vValue);
    /**
     * @brief Read a user information
     * @param _u16Index : Attribute to read, see @E_MD_ATTR_USER_INFOS
     * @param _pResult : Receives the value, must point to the attribute's type
     */
    virtual void _getValue(uint16_t _u16Index, void * _pResult);
    /**
     * @brief Read a text user information (QString cannot go through void *)
     * @param _u16Index : Attribute to read, see @E_MD_ATTR_USER_INFOS
     * @param _qsResult : Receives the value
     */
    virtual void _getQString(uint16_t _u16Index, QString * _qsResult);
    /**
     * @brief Reset a user information to its default value
     * @param _u16Index : Attribute to reset, see @E_MD_ATTR_USER_INFOS
     */
    virtual void _factoryReset(uint16_t _u16Index);
    /**
     * @brief Describe the type of every attribute
     */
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
