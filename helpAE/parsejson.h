#ifndef PARSEJSON_H
#define PARSEJSON_H

#include <stdint.h>
#include <stdio.h>
#include <QString>
#include <QList>
#include <QtWidgets/QCalendarWidget>
#include <QFile>

/****** Defines *******/


/****** Structs *******/
typedef struct
{
    uint16_t u16Year;
    QString sMonth;
    double dWorkDays;
    uint16_t u16TJM;
    double dDaysList;
}sDataForJson;

/****** Class *******/
class parseJson
{
public:
    /****** Constructor *******/
    parseJson();
    ~parseJson();

    /****** Public functions *******/
    void setData(sDataForJson _strData);

private:
    /****** Private functions *******/
    QJsonDocument getJson(void);

    /***** Private variables ******/
    QFile jsonFile;
};

#endif // PARSEJSON_H
