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
    /*
     * @brief Retrieve the data from the JSON to prepare it for the Word document
     * @details It takes @strDataJson data to put in Word to be readable for users
     * @param[in] _u16Year : Year asked
     * @param[in] sMonth : Month asked in string format
     * @param[in] _sOutputPath : Output PDF file path
     * return E_ERROR_DATA : status of the fonction
    */
    uint8_t getDataFromJson(uint16_t _u16Year, QString sMonth, QString * _sOutputPath);
    /*
     * @brief Set your output folder path for the pdf file
     * @param[in] _sOutputPath : Path of the folder to put the pdf file
    */
    void setOutputPath(QString _sOutputPath);
private:
    /****** Private functions *******/
    /*
     * @brief Convert the user data into Word billing and then into PDF
     * @param[in] _u16TJM : TJM for the month asked
     * @param[in] _u8WorkDays : Worked days for the month asked
     * @param[in] _u8WorkDays : Total price for the month asked
     * @param[in] _sOutputPath : Output PDF file path
     * return E_ERROR_DATA : status of the fonction
    */
    uint8_t convert(uint16_t _u16TJM, uint8_t _u8WorkDays, uint16_t _u16TotalPrice, QString * _sOutputPath);

    /***** Private variables ******/
    QFile jsonFile; /**< JSON file the user has filled */
    uint16_t u16TJM; /**< TJM for the month asked */
    uint8_t u8WorkDays; /**< Worked days for the month */
    uint16_t u16TotalPrice; /**< Total price for the month */
    QString sOutputFolderPath; /**< Output folder path */
};

#endif // CONVERTTOWORD_H
