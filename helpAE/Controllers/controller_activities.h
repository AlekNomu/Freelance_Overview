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

    void updateTVA(bool _bValue);

    void updateBillTerm(uint8_t _u8Index);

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
    /**
     * @brief This function checks if TVA needs to be activated
     */
    void checkTVA(void);
    /**
     * @brief Set the month gap according to the user choice on the UI
     */
    void updateMonthGap(void);
    /**
     * @brief Set the bill term date
     * @details This function provides securities on the min/max date the user can set
     * @param _bStart : True if app startup
     */
    void setBillTermDate(bool _bStart);

    /***** Private variables ******/
    Ui::MainWindow * pUI;

    Driver_Excel oDrvExcel;
    Driver_SQL oDrvSQL;
    sBillData sUserBillData;

    // Excel message box variables
    QMessageBox msgBoxExcel;
    QPushButton * btnOptionOpenExcel;
    QPushButton * btnOptionNoExcel;

    QString sFolderPath; // Folder path for output file
    QString sFilePathExcel;

    QModelIndexList qSelectedIndexes; // Indexes selected for the ListView

    uint8_t u8BillTerm; /**< Bill term choice from the user */
    bool bStarted; /**< true if the app is started */
};

#endif // CONTROLLER_ACTIVITIES_H
