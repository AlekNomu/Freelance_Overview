#ifndef CONTROLLER_BILLING_H
#define CONTROLLER_BILLING_H

/****** Includes *******/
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
    /**
     * @brief Action from UI to generate the bill file in docx & pdf
     */
    void generateBill(void);

private:
    /****** Private functions *******/
    void ManageProgressBar(void);

    /***** Private variables ******/
    Ui::MainWindow * pUI;

    Driver_Word oDrvWord; /**< Word driver object */
    // PDF message box variables
    QMessageBox msgBoxPDF; /**< Message box for PDF generation */
    QPushButton * btnOptionOpenPDF; /**< Button to open PDF file */
    QPushButton * btnOptionOKPDF; /**< Button to do not open PDF file */
};

#endif // CONTROLLER_BILLING_H
