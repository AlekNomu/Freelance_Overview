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
    uint16_t u16Year; /**< Current year selected */
    QString sMonth; /**< Current month selected in string format */
    double dWorkDays; /**< Number of days worked in the month */
    uint16_t u16TJM; /**< TJM for the current day */
    double dDaysListMorning; /**< List of days worked in the morning for a month */
    double dDaysListAfternoon; /**< List of days worked in the afternoon for a month */
}sDataForJson;

/****** Class *******/
class parseJson
{
public:
    /****** Constructor *******/
    parseJson();
    ~parseJson();

    /****** Public functions *******/
    /*
     * @brief Get the data given by the user to set it into a JSON
     * @details Open a JSON file and set data for the user
     * @param[in] _strData : see @sDataForJson for more information
    */
    void setData(sDataForJson _strData);

private:
    /****** Private functions *******/
    /*
     * @brief Get the JSON file and reads it
     * @return QJsonDocument JSON document
    */
    QJsonDocument getJson(void);
    QJsonDocument sortJsonYearsAndMonths(QJsonDocument _jsonDoc);

    /***** Private variables ******/
    QFile jsonFile; /**< JSON file the user has filled */
};

#endif // PARSEJSON_H
