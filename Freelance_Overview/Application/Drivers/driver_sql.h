#ifndef DRIVER_SQL_H
#define DRIVER_SQL_H

#include <stdint.h>
#include <QString>
#include <QtSql>
#include <QFile>

/****** Defines *******/

/****** Enum *******/

/****** Structures *******/
typedef struct
{
    uint16_t u16Year; /**< Current year selected */
    uint8_t u8Month; /**< Current month selected in string format */
    double dWorkDays; /**< Number of days worked in the month */
    uint16_t u16TJM; /**< TJM for the current day */
    uint32_t u32TotalMonth; /**< Total of money for a month (TJM * dWorkDays) */
    double dDaysListMorning; /**< List of days worked in the morning for a month */
    double dDaysListAfternoon; /**< List of days worked in the afternoon for a month */
    double dUrsaff; /**< Taxes for small companies */
    double dVl; /**< "Versement libératoire" for taxes */
    double dTaxeRate; /**< Taxes percentage */
    double dCosts; /**< All costs for a month */
    uint32_t u32MaxAE; /**< Max small company money for a year */
    uint8_t u8MonthGap; /**< The number of month gapped to receive the money from the bill */
    QString sBillTerm; /**< Bill term date in QString format dd/MM/yyyy */
    bool bIsTVA; /**< True if TVA has to be billed */
}sBillData;

/****** Class *******/
class Driver_SQL
{
public:
    /****** Constructor *******/
    Driver_SQL();
    ~Driver_SQL();

    /****** Public functions *******/
    /**
     * @brief Init the driver and the database
     */
    void init(void);
    /**
     * @brief Add a bill and its information into the database
     * @param[in] _sBillData : data struct for bill
     * @return true if added correctly
     */
    bool addBill(sBillData _sBillData);
    /**
     * @brief Delete a bill added in database
     * @param[in] _u16Year : Year selected
     * @param[in] _u8Month : Month selected
     * @return true if deleted
     */
    bool deleteBill(uint16_t _u16Year, uint8_t _u8Month);
    /**
     * @brief Get the user information from a given date to edit a bill or excel file
     * @param[in] _u16Year : Year asked
     * @param[in] _u8Month : Month asked
     * @param[in] _qListData : List of sBillData
     * @return true if OK
     */
    static bool getBillsFromGivenDateAndGap(uint16_t _u16Year, uint8_t _u8Month, QList<sBillData>& _qListData);
    /**
     * @brief Get the user information from a given date to edit a bill or excel file
     * @param[in] _u16Year : Year asked
     * @param[in] _u8Month : Month asked
     * @return refer to @sBillData
     */
    static sBillData getBillFromGivenDate(uint16_t _u16Year, uint8_t _u8Month);
    /**
     * @brief Get all the unique years in the database
     * @return A set of all the unique years in database
     */
    QSet<uint16_t> getUniqueYears(void);
    /**
     * @brief Get all the unique months in a year in the database
     * @return A set of all the unique months in a year in database
     */
    QSet<uint8_t> getMonthsForYear(uint16_t _u16Year);
    /**
     * @brief Get the total CA
     * @param[in] _u16Year : Selected year
     * @return The total CA for the given year
     */
    uint32_t getTotalCAForYear(uint16_t _u16Year);
    /**
     * @brief Get the total CA without one month
     * @param[in] _u16Year : Selected year
     * @param[in] _u8Month : Month to leave out
     * @return The total CA for the given year without this month
     */
    uint32_t getTotalCAForYearExceptMonth(uint16_t _u16Year, uint8_t _u8Month);
    /**
     * @brief Get the maximum taxe rate for a given year
     * @details Static to be asked by menubar controller
     * @param[in] _u16Year : Selected year
     * @return Average taxe rate for the year
     */
    static double getMaxTaxeRateForYear(uint16_t _u16Year);
    /**
     * @brief setTaxeRateForAllMonthsInYear
     * @param[in] _u16Year : Selected year
     * @param[in] _dTaxeRate : New taxe rate to update
     */
    static void setTaxeRateForAllMonthsInYear(uint16_t _u16Year, double _dTaxeRate);
    /**
     * @brief Get the sum of money earned for a year + monthgap
     * @details Static because it is used by the excel file
     * @param _u16Year : Year selected
     * @return Money earned or 0 if error
     */
    static uint32_t getTotalMonthByYearAndGap(uint16_t _u16Year);
    /**
     * @brief Get the sum of days worked for a year + monthgap
     * @details Static because it is used by the excel file
     * @param _u16Year : Year selected
     * @return Sum of days worked or 0 if error
     */
    static double getTotalDaysByYearAndGap(uint16_t _u16Year);
    /**
     * @brief Gives the status of database
     * @return true if opened
     */
    bool isOpened(void);

private:
    /****** Private functions *******/
    /**
     * @brief Create the database file and the table for notebooks
     * @return true if created
     */
    bool createDatabase(void);
    /**
     * @brief Open the database with QSQLITE
     * @return true if opened
     */
    bool openDatabase(void);
    /**
     * @brief Close the database
     * @warning not used, according to sqlite only open the database once
     */
    void closeDatabase(void);

    /***** Private variables ******/
    QSqlDatabase qDatabase; /**< Database where is stocked notebook datas */
    bool isDatabaseOpened; /**< True if database opened */
    QFile * pDatabaseFile; /**< Database file */
    QString sDatabaseFilePath; /**< Database file path */
};

#endif // DRIVER_SQL_H
