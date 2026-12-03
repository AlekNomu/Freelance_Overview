#ifndef CONTROLLER_BILLING_H
#define CONTROLLER_BILLING_H

/****** Includes *******/
#include <QMessageBox>
#include "driver_word.h"
#include "ui_mainwindow.h"
#include "mgt_modeldata.hpp"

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
    void init(Ui::MainWindow * _pUI, MD_Bill * _poMdBill);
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
    MD_Bill * poMDBill; /**< pointer to user infos MD */
    // PDF message box variables
    QMessageBox msgBoxPDF; /**< Message box for PDF generation */
    QPushButton * btnOptionOpenPDF; /**< Button to open PDF file */
    QPushButton * btnOptionOKPDF; /**< Button to do not open PDF file */
    uint8_t u8BillName; /**< Name of the bill (month or number) */
    uint32_t u32BillNumber; /**< Number of the bill */
};

#endif // CONTROLLER_BILLING_H
