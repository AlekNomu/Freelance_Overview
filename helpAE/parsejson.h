#ifndef PARSEJSON_H
#define PARSEJSON_H

#include <stdint.h>
#include <stdio.h>
#include <QString>
#include <QList>
#include <QtWidgets/QCalendarWidget>
#include <QFile>

/****** Defines *******/
// Define constants for JSON keys
#define KEY_ANNEE "Année"
#define KEY_YEAR "year"
#define KEY_YEARS "years"
#define KEY_MOIS "Mois"
#define KEY_MONTHS "months"
#define KEY_MONTH "month"
#define KEY_JOURTRAVAILLES "Jour(s) travaillé(s)"
#define KEY_WORKDAYS "workdays"
#define KEY_TJM "TJM"
#define KEY_TOTAL "Total"
#define KEY_DAYS_LIST "daysList"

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
