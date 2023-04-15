#ifndef CONVERTTOEXCEL_H
#define CONVERTTOEXCEL_H

#include <stdint.h>
#include <stdio.h>
#include <QString>
#include <QList>
#include <QtWidgets/QCalendarWidget>
#include <QFile>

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

    /***** Private variables ******/
    QFile jsonFile;
};

#endif // CONVERTTOEXCEL_H
