#ifndef DRIVER_EXCEL_H
#define DRIVER_EXCEL_H

#include <stdint.h>
#include <QString>
#include <QList>
#include <QtWidgets/QCalendarWidget>
#include <QFile>
#include "driver_sql.h"
// QXlsx
#include "xlsxdocument.h"
#include "xlsxformat.h"
/****** Structs *******/
typedef enum
{
    E_CELL_FORMAT_DEFAULT = 0,
    E_CELL_FORMAT_ITALIC,
    E_CELL_FORMAT_BOLD
}E_CELL_FORMAT;

typedef enum
{
    E_CELL_COLOR_DEFAULT = 0,
    E_CELL_COLOR_GREEN,
    E_CELL_COLOR_GRAY,
    E_CELL_COLOR_RED
}E_CELL_COLOR;

typedef enum
{
    E_CELL_BORDER_DEFAULT = 0,
    E_CELL_BORDER_ALL_THIN,
    E_CELL_BORDER_ALL_MEDIUM,
    E_CELL_BORDER_TOP_THICK,
}E_CELL_BORDER;

typedef enum
{
    E_CELL_FONT_SIZE_DEFAULT = 0,
    E_CELL_FONT_SIZE_BIG,
}E_CELL_FONT_SIZE;

typedef enum
{
    E_ARRAY_EARNED_MONTH = 0,
    E_ARRAY_URSAFF,
    E_ARRAY_TVA,
    E_ARRAY_TAXES,
    E_ARRAY_COST,
    E_ARRAY_TOTAL,
    E_ARRAY_REST,
    E_ARRAY_NB
}E_ARRAY_DATA;

/****** Class *******/
class Driver_Excel
{
public:
    /****** Constructor *******/
    Driver_Excel();
    ~Driver_Excel();

    /****** Public functions *******/
    void init(Driver_SQL * _poDriverSQL);
    /*
     * @brief Convert the JSON data into an Excel file
     * @details It takes @strDataJson data to put in Excel to be readable for users
     * return status if it worked or no
    */
    bool convert(void);

private:
    /****** Private functions *******/
    /**
     * @brief Create an overview page with some informations
     * @details It shows the information of net worth for the current year
     * @param[in] _u16Year : The current year
    */
    void setOverviewSheet(uint16_t _u16Year);
    /**
     * @brief Create an array with all the months
     * @details It shows all the data needed for every month in the current year
     * @param[in] _u16Year : The current year
     * @return number of months
    */
    uint8_t setArrayYear(uint16_t _u16Year);
    /**
     * @brief Create an array with all the quarters
     * @details It shows all the data needed for every quarters in the current year
     * @param[in] _u16Year : The current year
    */
    void setArrayQuarter(uint16_t _u16Year, uint8_t _u8MonthsNb);
    /**
     * @brief Write in file multiple texts for overview page
     * @param[in] _qslData : List of title(s) to write
     * @param[in] _fFirstFormat : First format on the first data
     */
    void writeInFile(const QStringList& _qslData, QXlsx::Format _fFirstFormat);
    /**
     * @brief Write multiple columns into the excel file
     * @param _sData : Title of the column
     * @param _dData : all the data to write refer to @E_ARRAY_DATA
     * @param _fDataFormat : The data format
     */
    void writeInFile(QString _sData, double _dData[E_ARRAY_NB], QXlsx::Format _fDataFormat);
    /**
     * @brief Write the array with the days worked for the current month selected
     * @details It selects the days worked in green and gray for not worked
     * @param[in] _u16Year : Year selected
     * @param[in] _u8Month : Month selected by the user
     * @param[in] _u64DaysWorkedMorning : Bitfield with the morning worked for the current month
     * @param[in] _u64DaysWorkedAfternoon : Bitfield with the afternoon worked for the current month
    */
    void writeDaysWorked(uint16_t _u16Year, uint8_t _u8Month, uint64_t _u64DaysWorkedMorning, uint64_t _u64DaysWorkedAfternoon);
    /**
     * @brief Write data into the excel
     * @details It writes data in the excel and go to the next row
     * @param[in] _sData : Name of the row to fill
     * @param[in] _pvData : Value of the raw in void mode
    */
    void writeInFile(QString _sData, QVariant _pvData);
    /**
     * @brief Get a pre made cell format
     * @details User selects a format for a cell and it is pre made
     * @param[in] _u8Format : See @E_CELL_FORMAT for more information
     * @param[in] _u8CellColor : See @E_CELL_COLOR for more information
     * @param[in] _u8CellAlignment : See @E_CELL_BORDER for more information
     * @param[in] _u8CellFontSize : See @E_CELL_FONT_SIZE for more information
     * @return return the format of the cell
    */
    QXlsx::Format getCellFormat(uint8_t _u8CellFormat = E_CELL_FORMAT_DEFAULT, uint8_t _u8CellColor = E_CELL_COLOR_DEFAULT, uint8_t _u8CellBorder = E_CELL_BORDER_DEFAULT, uint8_t _u8CellFontSize = E_CELL_FONT_SIZE_DEFAULT);
    /**
     * @brief Format for plain text without border
     * @return Cell format
     */
    QXlsx::Format formatDefault(void);
    /**
     * @brief Format for bold text with thin borders
     * @return Cell format
     */
    QXlsx::Format formatBold(void);
    /**
     * @brief Format for plain text with thin borders
     * @return Cell format
     */
    QXlsx::Format formatNormal(void);
    /**
     * @brief Format for a green cell with thin borders (worked, revenue)
     * @return Cell format
     */
    QXlsx::Format formatGreen(void);
    /**
     * @brief Format for a gray cell with thin borders (not worked)
     * @return Cell format
     */
    QXlsx::Format formatGray(void);
    /**
     * @brief Format for a big bold title
     * @return Cell format
     */
    QXlsx::Format formatTitle(void);

    /***** Private variables ******/
    QXlsx::Document * _pExcel; /**< Excel document for QT */
    Driver_SQL * poDriverSQL; /**< SQL driver pointer */
    sBillData sUserBillData; /**< User bill datas */
    uint16_t u16Row; /**< Current row used in the excel file */
    uint16_t u16Col; /**< Current col used in the excel file */
    QString sOutputFolderPath; /**< Output folder path */
};

#endif // DRIVER_EXCEL_H
