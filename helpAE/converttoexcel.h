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

/****** Defines *******/


/****** Structs *******/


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
    */
    void writeInFile(QString _sData, QVariant _pvData);
    /***** Private variables ******/
    QFile jsonFile; /**< JSON file the user has filled */
    QXlsx::Document excel; /**< Excel document for QT */
    uint16_t u16Row; /**< Current row used in the excel file */
    uint16_t u16Col; /**< Current col used in the excel file */
    QString sOutputFolderPath; /**< Output folder path */
};

#endif // CONVERTTOEXCEL_H
