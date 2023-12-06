#ifndef CONTROLLER_ACTIVITIES_H
#define CONTROLLER_ACTIVITIES_H

/****** Includes *******/
#include <stdint.h>
#include <QString>
#include "Drivers/driver_excel.h"
#include "Drivers/driver_sql.h"
#include "Modeldatas/md_user_infos.h"
#include "Modeldatas/md_bill.h"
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
    /**
     * @brief Action from UI to generate excel file
     */
    void generateExcel(void);
    /**
     * @brief Action from UI to add billing
     */
    void addBilling(void);
    /**
     * @brief Action from UI to delete a bill
     */
    void deleteBilling(void);
    /**
     * @brief Action from UI to clear the selection of days
     */
    void clearDaysSelection(void);
    /**
     * @brief Action from UI to update the year on activities
     */
    void updateYear(void);
    /**
     * @brief Action from UI to update the month on activities
     */
    void updateMonth(uint8_t _u8Index);
    /**
     * @brief Action from UI to select all the workable days in the selection
     */
    void selectWorkableDays(void);
    /**
     * @brief Action from UI to update the TVA (true or false)
     */
    void updateTVA(bool _bValue);
    /**
     * @brief Action from UI to update your bill term
     */
    void updateBillTerm(uint8_t _u8Index);

private:
    /****** Private functions *******/
    /**
     * @brief Verify if the data given by the user are correct
     * @details It takes @strDataJson data to verify
    */
    bool verifyData(void);
    /**
     * @brief Set all the days for the current month selected
     * @details Fill the listView with elements like : "Monday 1"
     * @param[in] _u16Year : Year to select
     * @param[in] _u8Month : Month to select
    */
    void setTableView(uint16_t _u16Year, uint8_t _u8Month);
    /**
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

    Driver_Excel oDrvExcel; /**< Excel driver object */
    Driver_SQL oDrvSQL; /**< SQL driver object */
    MD_User_Infos oMD_User_Infos; /**< User information MD object */
    MD_Bill oMD_Bill; /**< Bill modeldata object  */
    sBillData sUserBillData; /**< All user data to make a bill */

    QString sFolderPath; // Folder path for output file
    QString sFilePathExcel; /**< Output file path for Excel file */

    QModelIndexList qSelectedIndexes; // Indexes selected for the ListView

    uint8_t u8BillTerm; /**< Bill term choice from the user */
    bool bStarted; /**< true if the app is started */
};

#endif // CONTROLLER_ACTIVITIES_H
