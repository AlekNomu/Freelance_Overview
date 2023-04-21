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

    /***** Private variables ******/
    QFile jsonFile; /**< JSON file the user has filled */
};

#endif // PARSEJSON_H
