#ifndef CONTROLLER_MENUBAR_H
#define CONTROLLER_MENUBAR_H

/****** Includes *******/
#include <QString>
#include "ui_mainwindow.h"
#include "mgt_modeldata.hpp"

/****** Defines *******/

/****** Enum *******/

/****** Structures *******/

/****** Class *******/
class Controller_MenuBar : public QMainWindow
{
public:
    /****** Constructor *******/
    Controller_MenuBar();
    ~Controller_MenuBar();

    /****** Public functions *******/
    /**
     * @brief Init the display for tabView for date
     * @param[in] ui : UI pointer of the mainwindow
     */
    void init(Ui::MainWindow * _pUI, MD_User_Infos * _poMdUserInfos, MD_Bill * _poMdBill);
    /**
     * @brief Action from UI to display about popup
     */
    void displayAbout(void);
    /**
     * @brief Action from UI to display how to use popup
     */
    void displayHowToUse(void);
    /**
     * @brief Action from UI to select the user directory for output files
     */
    void UserDirectorySelection(void);
    /**
     * @brief Action from UI to set the user information
     */
    void setUserInformation(void);
    /**
     * @brief Action from UI to edit the bill name
     */
    void editBillName(void);
    /**
     * @brief Action from UI to edit the tax rate
     */
    void editTaxRate(void);

private:
    /****** Private functions *******/


    /***** Private variables ******/
    Ui::MainWindow * pUI;
    MD_User_Infos * poMDUserInfos; /**< pointer to user infos MD */
    MD_Bill * poMDBill; /**< pointer to user infos MD */
    QString sFolderPath; /**< Folder path to set for output files */
};

#endif // CONTROLLER_MENUBAR_H
