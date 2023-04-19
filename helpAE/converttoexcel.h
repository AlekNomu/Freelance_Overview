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
    bool convert(void);

private:
    /****** Private functions *******/
    void writeInFile(QString _sData, QVariant _pvData);
    /***** Private variables ******/
    QFile jsonFile;
    QXlsx::Document excel; // Excel file for QT
    uint16_t u16Row;
    uint16_t u16Col;
};

#endif // CONVERTTOEXCEL_H
