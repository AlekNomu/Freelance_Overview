#ifndef CONVERTTOWORD_H
#define CONVERTTOWORD_H

#include <stdint.h>
#include <stdio.h>
#include <QString>
#include <QList>
#include <QtWidgets/QCalendarWidget>
#include <QFile>

/****** Defines *******/
#define FILE_TYPE_DOCX "docx"
#define FILE_TYPE_PDF "pdf"

/****** Structs *******/
typedef enum
{
    E_ERROR_NO = 0,
    E_ERROR_JSON_WRONG,
    E_ERROR_NO_YEAR,
    E_ERROR_NO_MONTH,
    E_ERROR_NO_DATA,
    E_ERROR_PYTHON_NO_PATH,
}E_ERROR_DATA;

/****** Class *******/
class convertToWord
{
public:
    /****** Constructor *******/
    convertToWord();
    ~convertToWord();

    /****** Public functions *******/
    uint8_t getDataFromJson(uint16_t _u16Year, QString sMonth, QString * _sOutputPath);
private:
    /****** Private functions *******/
    uint8_t convert(uint16_t _u16TJM, uint8_t _u8WorkDays, QString * _sOutputPath);

    /***** Private variables ******/
    QFile jsonFile;
    uint16_t u16TJM;
    uint8_t u8WorkDays;
};

#endif // CONVERTTOWORD_H
