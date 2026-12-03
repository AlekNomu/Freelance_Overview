#ifndef CONTROLLER_ACTIVITIES_H
#define CONTROLLER_ACTIVITIES_H

/****** Includes *******/
#include <stdint.h>
#include <QString>
#include "driver_excel.h"
#include "driver_sql.h"
#include "ui_mainwindow.h"
#include "mgt_modeldata.hpp"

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
     * @brief Fill the selectors and the days table, and open the database
     * @param[in] _pUI : Main window UI
     * @param[in] _poMdUserInfos : User information (rates, output folder)
     * @param[in] _poMdBill : Invoice settings
     */
    void init(Ui::MainWindow * _pUI, MD_User_Infos * _poMdUserInfos, MD_Bill * _poMdBill);
    /**
     * @brief Create the Excel file and open it
     */
    void generateExcel(void);
    /**
     * @brief Save the selected month, after confirmation if it is already saved
     */
    void addBilling(void);
    /**
     * @brief Delete the selected month, after confirmation
     */
    void deleteBilling(void);
    /**
     * @brief Unselect every day of the table
     */
    void clearDaysSelection(void);
    /**
     * @brief Apply the year chosen in the year selector
     */
    void updateYear(void);
    /**
     * @brief Apply the month chosen in the month selector
     * @param[in] _u8Index : Index in the selector (0 for January)
     */
    void updateMonth(uint8_t _u8Index);
    /**
     * @brief Select every morning and afternoon from Monday to Friday
     */
    void selectWorkableDays(void);
    /**
     * @brief Enable or disable VAT, and save the choice
     * @param[in] _bValue : True to enable VAT
     */
    void updateTVA(bool _bValue);
    /**
     * @brief Apply the payment term chosen in the selector
     * @param[in] _u8Index : BILL_TERM_MONTH (end of next month) or BILL_TERM_DATE_CHOICE (chosen date)
     */
    void updateBillTerm(uint8_t _u8Index);

private:
    /****** Private functions *******/
    /**
     * @brief Read the selected days and the user rates, compute the revenue and check the month
     * @return True if the month can be saved
     */
    bool verifyData(void);
    /**
     * @brief Fill the days table with every day of a month
     * @param[in] _u16Year : Year
     * @param[in] _u8Month : Month (1 to 12)
     */
    void setTableView(uint16_t _u16Year, uint8_t _u8Month);
    /**
     * @brief Read the selected half days into the month data
     */
    void getTableData(void);
    /**
     * @brief Ask the user to enable VAT if a VAT threshold is reached
     */
    void checkTVA(void);
    /**
     * @brief Compute the due date and the month gap from the chosen payment term
     */
    void updateMonthGap(void);
    /**
     * @brief Set the allowed range and the default value of the due date picker
     * @param[in] _bStart : True at startup (range starts today), false after a month change
     */
    void setBillTermDate(bool _bStart);

    /***** Private variables ******/
    Ui::MainWindow * pUI;

    Driver_Excel oDrvExcel; /**< Excel driver object */
    Driver_SQL oDrvSQL; /**< SQL driver object */
    MD_User_Infos * poMDUserInfos; /**< pointer to user infos MD */
    MD_Bill * poMDBill; /**< pointer to user infos MD */
    sBillData sUserBillData; /**< All user data to make a bill */

    QString sFolderPath; // Folder path for output file
    QString sFilePathExcel; /**< Output file path for Excel file */

    QModelIndexList qSelectedIndexes; // Indexes selected for the ListView

    uint8_t u8BillTerm; /**< Bill term choice from the user */
    bool bStarted; /**< true if the app is started */
};

#endif // CONTROLLER_ACTIVITIES_H
