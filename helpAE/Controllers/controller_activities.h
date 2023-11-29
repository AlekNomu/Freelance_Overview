#ifndef CONTROLLER_ACTIVITIES_H
#define CONTROLLER_ACTIVITIES_H

/****** Includes *******/
#include <stdint.h>
#include <stdio.h>
#include <QString>
#include <QMessageBox>
#include "Drivers/driver_excel.h"
#include "Drivers/driver_sql.h"
#include "ui_mainwindow.h"

/****** Defines *******/

/****** Enum *******/

/****** Structures *******/

/****** Class *******/
class Controller_Activities : public QMainWindow
{
public:
    /****** Constructor *******/
    Controller_Activities();
    ~Controller_Activities();

    /****** Public functions *******/
    /**
     * @brief Init the display for tabView for date
     * @param[in] ui : UI pointer of the mainwindow
     */
    void init(Ui::MainWindow * _pUI);

    void generateExcel(void);

    void addBilling(void);

    void deleteBilling(void);

    void clearDaysSelection(void);

    void updateYear(void);

    void updateMonth(uint8_t _u8Index);

    void selectWorkableDays(void);

private:
    /****** Private functions *******/
    /*
     * @brief Verify if the data given by the user are correct
     * @details It takes @strDataJson data to verify
    */
    bool verifyData(void);
    /*
     * @brief Set all the days for the current month selected
     * @details Fill the listView with elements like : "Monday 1"
     * param[in] _u16Year : Year to select
     * param[in] _u8Month : Month to select
    */
    void setTableView(uint16_t _u16Year, uint8_t _u8Month);
    /*
     * @brief Get all the data from the tableView
     * @details It get the data and fill the struct to apply later
    */
    void getTableData(void);

    /***** Private variables ******/
    Ui::MainWindow * pUI;

    Driver_Excel oDrvExcel;
    Driver_SQL oDrvSQL;
    sBillData sUserBillData;

    // Excel message box variables
    QMessageBox msgBoxExcel;
    QPushButton * btnOptionOpenExcel;
    QPushButton * btnOptionOKExcel;
    QString sFilePathExcel;

    QString sFolderPath; // Folder path for output file

    QString sYear; // Year in string
    QString sTJM; // TJM in string
    uint8_t u8Month; // Month in number
    QModelIndexList qSelectedIndexes; // Indexes selected for the ListView

    double dUrsaff; // Ursaff costs in %
    double dVl; // Versement libératoire costs in %
    uint16_t u16Costs; // All costs (insurance etc ...)
    uint32_t u32MaxAE; // Max € for a year as AE

};

#endif // CONTROLLER_ACTIVITIES_H
