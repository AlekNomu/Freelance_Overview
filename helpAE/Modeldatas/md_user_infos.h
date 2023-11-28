#ifndef MD_USER_INFOS_H
#define MD_USER_INFOS_H

#include <stdint.h>
#include <stdio.h>
#include <QString>

/****** Defines *******/

/****** Enum *******/

class MD_User_Infos
{
public:
    /****** Constructor *******/
    MD_User_Infos();
    ~MD_User_Infos();

    /*
     * @brief Get all user datas (URSAFF, VL, costs etc..) to save it
     * @details It is used later for Excel + calculation
     * @param _sName : Name of the attribute
     * @param _vValue : Value of the attribute to save
    */
    static void saveUserData(QString _sName, const QVariant& _vValue);
    /*
     * @brief Get all user datas saved
     * @details It is used later for Excel + calculation
     * @param _sName : Name of the attribute
     * @param _vValue : Value of the attribute to load
    */
    static bool loadUserData(QString _sName,  QVariant& _vValue);
    /*
     * @brief Save the folder path for output files
     * param[in] _sFolderPath : folder path
    */
    static void saveFolderPath(QString _sFolderPath);
    /*
     * @brief Load the folder path from settings to apply it later
     * return the folder path
    */
    static QString loadFolderPath(void);
private:

};

#endif // MD_USER_INFOS_H
