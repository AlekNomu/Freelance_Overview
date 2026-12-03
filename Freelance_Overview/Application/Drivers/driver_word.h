#ifndef DRIVER_WORD_H
#define DRIVER_WORD_H

#include <stdint.h>
#include <QString>
#include <QList>
#include <QtWidgets/QCalendarWidget>
#include <QFile>
#include <QProcess>
#include "driver_sql.h"

/****** Constants *******/
constexpr const char * FILE_TYPE_DOCX = "docx";
constexpr const char * FILE_TYPE_PDF = "pdf";

/****** Structs *******/
typedef enum
{
    E_ERROR_NO = 0,
    E_ERROR_NO_DATA,
    E_ERROR_PYTHON_NO_PATH,
    E_ERROR_FILE_EXIST,
}E_ERROR_DATA;

/****** Class *******/
class Driver_Word
{
public:
    /****** Constructor *******/
    Driver_Word();
    ~Driver_Word();

    /****** Public functions *******/
    /*
     * @brief Convert the user data into Word billing and then into PDF
     * @param[in] sUserBillData : refer to @sBillData
     * @param[in] _sOutputPath : Output PDF file path
     * return E_ERROR_DATA : status of the fonction
    */
    uint8_t convert(sBillData sUserBillData, QString * _sOutputPath);
    /**
     * @brief Wait the process of python file to be finished
     * @return return error see @E_ERROR_DATA
     */
    uint8_t waitForFinished(void);
private:
    /****** Private functions *******/


    /***** Private variables ******/
    QProcess vProcess; /**< Process for python file */
    QString sOutputFolderPath; /**< Output folder path */
};

#endif // DRIVER_WORD_H
