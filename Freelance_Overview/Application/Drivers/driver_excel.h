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
    /**
     * @brief Give the database driver to read the saved months from
     * @param[in] _poDriverSQL : Database driver
     */
    void init(Driver_SQL * _poDriverSQL);
    /**
     * @brief Create Freelance_Overview.xlsx in the output folder, with every saved year
     * @return True if the file was created, false if no month is saved
     */
    bool convert(void);

private:
    /****** Private functions *******/
    /**
     * @brief Create the overview sheet of a year: months, quarters, net incomes and days left
     * @param[in] _u16Year : Year
     */
    void setOverviewSheet(uint16_t _u16Year);
    /**
     * @brief Write the array of the months paid in a year, with the total and the average
     * @param[in] _u16Year : Payment year
     * @return Number of months paid
     */
    uint8_t setArrayYear(uint16_t _u16Year);
    /**
     * @brief Write the array of the quarters of a year, with the total
     * @param[in] _u16Year : Payment year
     * @param[in] _u8MonthsNb : Rows used by the yearly array, to write the quarters under it
     */
    void setArrayQuarter(uint16_t _u16Year, uint8_t _u8MonthsNb);
    /**
     * @brief Write titles on the current row, then go to the next row
     * @param[in] _qslData : Titles
     * @param[in] _fFirstFormat : Format of the first title
     */
    void writeInFile(const QStringList& _qslData, QXlsx::Format _fFirstFormat);
    /**
     * @brief Write a labelled row of amounts, then go to the next row
     * @param[in] _sData : Row label
     * @param[in] _dData : Amounts, see @E_ARRAY_DATA
     * @param[in] _fDataFormat : Format of the amounts
     */
    void writeInFile(QString _sData, double _dData[E_ARRAY_NB], QXlsx::Format _fDataFormat);
    /**
     * @brief Write the days of a month, worked half days in green and the others in gray
     * @param[in] _u16Year : Year
     * @param[in] _u8Month : Month (1 to 12)
     * @param[in] _u64DaysWorkedMorning : Mornings worked, one bit per day
     * @param[in] _u64DaysWorkedAfternoon : Afternoons worked, one bit per day
     */
    void writeDaysWorked(uint16_t _u16Year, uint8_t _u8Month, uint64_t _u64DaysWorkedMorning, uint64_t _u64DaysWorkedAfternoon);
    /**
     * @brief Write a label and its value, then go to the next row
     * @param[in] _sData : Label
     * @param[in] _pvData : Value
     */
    void writeInFile(QString _sData, QVariant _pvData);
    /**
     * @brief Build a cell format
     * @param[in] _u8CellFormat : Font style, see @E_CELL_FORMAT
     * @param[in] _u8CellColor : Background color, see @E_CELL_COLOR
     * @param[in] _u8CellBorder : Borders, see @E_CELL_BORDER
     * @param[in] _u8CellFontSize : Font size, see @E_CELL_FONT_SIZE
     * @return Cell format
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
