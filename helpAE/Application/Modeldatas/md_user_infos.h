#ifndef MD_USER_INFOS_H
#define MD_USER_INFOS_H

#include <stdint.h>
#include <QString>

/****** Defines *******/
#define MD_USER_INFOS_OFFSET (0)
#define DEFAULT_TJM (400)
#define DEFAULT_URSAFF (0.213)
#define DEFAULT_VL (0.022)
#define DEFAULT_TAXES (0.195)
#define DEFAULT_COSTS (50)
#define DEFAULT_MAX_AE (77700)
#define DEFAULT_TVA (false)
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

class MD_User_Infos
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
     * @brief Get all user datas (URSAFF, VL, costs etc..) to save it
     * @details It is used later for Excel + calculation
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
    /**
     * @brief Get the value of @sFolderPath
     * @details Do this methode for QString because we can't return QString in void *
    */
    static QString getFolderPath(void);
private:
    static uint16_t u16TJM; /**< Your daily income for a work day */
    static double dUrsaff; /**< Ursaff tax rate */
    static double dVl; /**< Your rate of final taxes */
    static double dTaxeRate; /**< Your rate of taxes */
    static uint16_t u16Costs; /**< Costs of your company for a month */
    static uint32_t u32MaxAE; /**< Maximum money you can earn */
    static bool bIsTVA; /**< True if the TVA is activated */
    static QString sFolderPath; /**< Folder path for billing or overview files */


};

#endif // MD_USER_INFOS_H
