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
    /**
     * @brief Start the generation of the Word invoice and its PDF (Python script)
     * @param[in] sUserBillData : Month to invoice
     * @param[out] _sOutputPath : Path of the generated .docx
     * @return Status, see @E_ERROR_DATA
     */
    uint8_t convert(sBillData sUserBillData, QString * _sOutputPath);
    /**
     * @brief Wait for the Python script to finish
     * @return Status, see @E_ERROR_DATA
     */
    uint8_t waitForFinished(void);
private:
    /****** Private functions *******/


    /***** Private variables ******/
    QProcess vProcess; /**< Process for python file */
    QString sOutputFolderPath; /**< Output folder path */
};

#endif // DRIVER_WORD_H
