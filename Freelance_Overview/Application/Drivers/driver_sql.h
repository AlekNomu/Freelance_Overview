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
     * @brief Create the database if needed and open it
     */
    void init(void);
    /**
     * @brief Save a month of activity, replacing the month if it is already saved
     * @param[in] _sBillData : Month to save
     * @return True if saved
     */
    bool addBill(sBillData _sBillData);
    /**
     * @brief Delete a saved month
     * @param[in] _u16Year : Year of the month
     * @param[in] _u8Month : Month (1 to 12)
     * @return True if the query succeeded
     */
    bool deleteBill(uint16_t _u16Year, uint8_t _u8Month);
    /**
     * @brief Get the months paid in a given month, using their payment term
     * @param[in] _u16Year : Payment year
     * @param[in] _u8Month : Payment month (1 to 12)
     * @param[out] _qListData : Months paid
     * @return True if at least one month with revenue is paid
     */
    static bool getBillsFromGivenDateAndGap(uint16_t _u16Year, uint8_t _u8Month, QList<sBillData>& _qListData);
    /**
     * @brief Get a saved month
     * @param[in] _u16Year : Year of the month
     * @param[in] _u8Month : Month (1 to 12)
     * @return The saved month, with every field at 0 if it is not saved
     */
    static sBillData getBillFromGivenDate(uint16_t _u16Year, uint8_t _u8Month);
    /**
     * @brief Get the years that have at least one saved month
     * @return Years found
     */
    QSet<uint16_t> getUniqueYears(void);
    /**
     * @brief Get the saved months of a year
     * @param[in] _u16Year : Year
     * @return Months found (1 to 12)
     */
    QSet<uint8_t> getMonthsForYear(uint16_t _u16Year);
    /**
     * @brief Get the revenue of a year, by month of work
     * @param[in] _u16Year : Year
     * @return Revenue (€)
     */
    uint32_t getTotalCAForYear(uint16_t _u16Year);
    /**
     * @brief Get the revenue of a year without one month, used when that month is saved again
     * @param[in] _u16Year : Year
     * @param[in] _u8Month : Month to leave out (1 to 12)
     * @return Revenue (€)
     */
    uint32_t getTotalCAForYearExceptMonth(uint16_t _u16Year, uint8_t _u8Month);
    /**
     * @brief Get the highest income tax rate saved in a year
     * @param[in] _u16Year : Year
     * @return Tax rate (0.195 for 19.5 %)
     */
    static double getMaxTaxeRateForYear(uint16_t _u16Year);
    /**
     * @brief Set the income tax rate of every saved month of a year
     * @param[in] _u16Year : Year
     * @param[in] _dTaxeRate : New tax rate
     */
    static void setTaxeRateForAllMonthsInYear(uint16_t _u16Year, double _dTaxeRate);
    /**
     * @brief Get the revenue paid in a year, using the payment terms
     * @param[in] _u16Year : Payment year
     * @return Revenue (€), 0 on error
     */
    static uint32_t getTotalMonthByYearAndGap(uint16_t _u16Year);
    /**
     * @brief Get the days worked for the months paid in a year, using the payment terms
     * @param[in] _u16Year : Payment year
     * @return Days worked (half days kept), 0 on error
     */
    static double getTotalDaysByYearAndGap(uint16_t _u16Year);
    /**
     * @brief Tell if the database is open
     * @return True if open
     */
    bool isOpened(void);

private:
    /****** Private functions *******/
    /**
     * @brief Create the database file and the Billing table if they do not exist
     * @return True if created
     */
    bool createDatabase(void);
    /**
     * @brief Open the SQLite database
     * @return True if open
     */
    bool openDatabase(void);
    /**
     * @brief Close the database
     * @warning Not used: SQLite keeps the database open for the whole session
     */
    void closeDatabase(void);

    /***** Private variables ******/
    QSqlDatabase qDatabase; /**< Database where is stocked notebook datas */
    bool isDatabaseOpened; /**< True if database opened */
    QFile * pDatabaseFile; /**< Database file */
    QString sDatabaseFilePath; /**< Database file path */
};

#endif // DRIVER_SQL_H
