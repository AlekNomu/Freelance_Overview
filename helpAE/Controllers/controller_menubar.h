#ifndef CONTROLLER_MENUBAR_H
#define CONTROLLER_MENUBAR_H

/****** Includes *******/
#include <stdint.h>
#include <stdio.h>
#include <QString>
#include <QMessageBox>
#include "ui_mainwindow.h"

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
    void init(Ui::MainWindow * _pUI);

    void displayAbout(void);
    void displayHowToUse(void);
    void UserDirectorySelection(void);
    void setUserInformation(void);
    void editBillName(void);
    void editBillTerm(void);
    void editTaxRate(void);

private:
    /****** Private functions *******/


    /***** Private variables ******/
    Ui::MainWindow * pUI;

    QString sFolderPath;
};

#endif // CONTROLLER_MENUBAR_H
