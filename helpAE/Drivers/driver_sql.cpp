#include "driver_sql.h"
#include <QDebug>
#include "Utils/sql_queries.h"
#include <QDate>
#include <QCoreApplication>
#include <QMessageBox>
#include <memory>
/****** Defines *******/

Driver_SQL::Driver_SQL()
{
    isDatabaseOpened = false;
    QString sFilePath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    QDir helpAEDirectory(sFilePath);

    // Create the directory if not created
    if (!helpAEDirectory.exists())
    {
        helpAEDirectory.mkpath(sFilePath);
    }

    sDatabaseFilePath = sFilePath + "/" + "database.db";

    pDatabaseFile = new QFile(sDatabaseFilePath);
}

Driver_SQL::~Driver_SQL()
{

}

void Driver_SQL::init(void)
{
    createDatabase();
}

bool Driver_SQL::openDatabase(void)
{
    bool _bResult = false;

    // Add database and fill path
    qDatabase = QSqlDatabase::addDatabase("QSQLITE");
    qDatabase.setDatabaseName(sDatabaseFilePath);

    // Check if the database is valid
    if (!qDatabase.isValid()) {
#ifdef QT_DEBUG
        qDebug() << "Impossible to add database. Erreur : " << qDatabase.lastError().text();
#endif
        return false;
    }

    // Open the database
    if (!qDatabase.open())
    {
#ifdef QT_DEBUG
        qDebug() << "Database not opened" << qDatabase.lastError();
#endif
        return _bResult; // Could not open database
    }

    _bResult = true;
    isDatabaseOpened = true;
    return _bResult;
}

void Driver_SQL::closeDatabase(void)
{
    isDatabaseOpened = false;
    qDatabase.close();
}

bool Driver_SQL::isOpened(void)
{
    return isDatabaseOpened;
}

bool Driver_SQL::createDatabase(void)
{
    bool _bResult = false;

    // Verify if the file exists, if not create it
    if (!pDatabaseFile->exists())
    {
        if (pDatabaseFile->open(QIODevice::ReadWrite))
        {
            pDatabaseFile->close(); // File created !
        }
        else
        {
            return _bResult; // Could not create the database file
        }
    }

    // Could not open database
    if(!openDatabase())
    {
        return _bResult;
    }

    QSqlQuery _qQuery;
    // Send the query to create the table notebook in database
    if(!_qQuery.exec(QUERY_CREATE_TABLE_BILLING))
    {
#ifdef QT_DEBUG
        qDebug() << "Erreur : " << _qQuery.lastError().text();
#endif
    }

    return _bResult;
}

bool Driver_SQL::addBill(sBillData _sBillData)
{
    bool _bResult = false;
    QSqlQuery query(qDatabase);

    // Prepare the query to add a notebook
    query.prepare(QUERY_ADD_BILL);

    // fill the datas
    query.bindValue(":month", _sBillData.u8Month);
    query.bindValue(":year", _sBillData.u16Year);
    query.bindValue(":workdays", _sBillData.dWorkDays);
    query.bindValue(":tjm", _sBillData.u16TJM);
    query.bindValue(":dayslistmorning", _sBillData.dDaysListMorning);
    query.bindValue(":dayslistafternoon", _sBillData.dDaysListAfternoon);
    query.bindValue(":monthgap", _sBillData.u8MonthGap);
    query.bindValue(":tva", _sBillData.bisTVA);

    // Execute the query when all datas are filled
    if (!query.exec()) {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << query.lastError().text();
#endif
        return _bResult;
    }

    _bResult = true;
    return _bResult;
}

bool Driver_SQL::deleteBill(uint16_t _u16Year, uint8_t _u8Month)
{
    bool _bResult = false;
    QSqlQuery _qQuery(qDatabase);

    // Prepare the query to delete an element by date
    _qQuery.prepare(QUERY_DELETE_BILL_BY_REF);
    _qQuery.bindValue(":year", _u16Year);
    _qQuery.bindValue(":month", _u8Month);

    if (!_qQuery.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        _bResult = false;
    }
    else
    {
        _bResult = true;
    }

    return _bResult;
}
