#ifndef CONTROLLER_BILLING_H
#define CONTROLLER_BILLING_H

/****** Includes *******/
#include <stdint.h>
#include <stdio.h>
#include <QString>
#include <QMessageBox>
#include "Drivers/driver_word.h"
#include "ui_mainwindow.h"

/****** Defines *******/

/****** Enum *******/

/****** Structures *******/

/****** Class *******/
class Controller_Billing : public QMainWindow
{
    Q_OBJECT
public:
    /****** Constructor *******/
    Controller_Billing(QWidget *parent = nullptr);
    ~Controller_Billing();

    /****** Public functions *******/
    /**
     * @brief Init the display for tabView for date
     * @param[in] ui : UI pointer of the mainwindow
     */
    void init(Ui::MainWindow * _pUI);

    void generateBill(void);

private:
    /****** Private functions *******/
    void ManageProgressBar(void);

    /***** Private variables ******/
    Ui::MainWindow * pUI;

    Driver_Word oDrvWord;
    // PDF message box variables
    QMessageBox msgBoxPDF;
    QPushButton * btnOptionOpenPDF;
    QPushButton * btnOptionOKPDF;
};

#endif // CONTROLLER_BILLING_H
