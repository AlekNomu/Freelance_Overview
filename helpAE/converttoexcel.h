#ifndef CONVERTTOEXCEL_H
#define CONVERTTOEXCEL_H

#include <stdint.h>
#include <stdio.h>
#include <QString>
#include <QList>
#include <QtWidgets/QCalendarWidget>
#include <QFile>
// QXlsx
#include "xlsxdocument.h"
#include "xlsxchartsheet.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"
#include "xlsxrichstring.h"
#include "xlsxworkbook.h"
#include "xlsxformat.h"

/****** Defines *******/


/****** Structs *******/
typedef enum
{
    E_CELL_FORMAT_BOLD = 0,
    E_CELL_FORMAT_ITALIC,
    E_CELL_FORMAT_CENTER,
    E_CELL_FORMAT_GREEN,
    E_CELL_FORMAT_RED,
    E_CELL_FORMAT_BIG_BORDER
}E_CELL_FORMAT;

/****** Class *******/
class convertToExcel
{
public:
    /****** Constructor *******/
    convertToExcel();
    ~convertToExcel();

    /****** Public functions *******/
    /*
     * @brief Convert the JSON data into an Excel file
     * @details It takes @strDataJson data to put in Excel to be readable for users
     * return status if it worked or no
    */
    bool convert(void);
    /*
     * @brief Set your output folder path for the excel file
     * @param[in] _sOutputPath : Path of the folder to put the excel file
    */
    void setOutputPath(QString _sOutputPath);

private:
    /****** Private functions *******/
    /*
     * @brief Write data into the excel
     * @details It writes data in the excel and go to the next row
     * @param[in] _sData : Name of the row to fill
     * @param[in] _pvData : Value of the raw in void mode
     * @param[in] _pvData2 : Second value of the raw in void mode
    */
    void writeInFile(QString _sData, QVariant _pvData, QVariant _pvData2);
    /*
     * @brief Get a pre made cell format
     * @details User selects a format for a cell and it is pre made
     * @param[in] _u8Format : See @E_CELL_FORMAT for more information
     * @return return the format of the cell
    */
    QXlsx::Format getCellFormat(uint8_t _u8Format);

    /***** Private variables ******/
    QFile jsonFile; /**< JSON file the user has filled */
    QXlsx::Document excel; /**< Excel document for QT */
    uint16_t u16Row; /**< Current row used in the excel file */
    uint16_t u16Col; /**< Current col used in the excel file */
    QString sOutputFolderPath; /**< Output folder path */
};

#endif // CONVERTTOEXCEL_H
