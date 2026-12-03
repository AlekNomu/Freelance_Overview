#include "driver_sql.h"
#include <QDebug>
#include "common.h"
#include "sql_queries.h"
/****** Defines *******/

Driver_SQL::Driver_SQL()
{
    isDatabaseOpened = false;
    QString sFilePath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    QDir appDataDirectory(sFilePath);

    // Create the directory if not created
    if (!appDataDirectory.exists())
    {
        appDataDirectory.mkpath(sFilePath);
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

    // A month is saved only once: saving it again replaces the previous entry
    qDatabase.transaction();

    if (!deleteBill(_sBillData.u16Year, _sBillData.u8Month))
    {
        qDatabase.rollback();
        return _bResult;
    }

    // Prepare the query to add a notebook
    query.prepare(QUERY_ADD_BILL);

    // fill the datas
    query.bindValue(":month", _sBillData.u8Month);
    query.bindValue(":year", _sBillData.u16Year);
    query.bindValue(":workdays", _sBillData.dWorkDays);
    query.bindValue(":tjm", _sBillData.u16TJM);
    query.bindValue(":totalmonth", _sBillData.u32TotalMonth);
    query.bindValue(":dayslistmorning", _sBillData.dDaysListMorning);
    query.bindValue(":dayslistafternoon", _sBillData.dDaysListAfternoon);
    query.bindValue(":ursaff", _sBillData.dUrsaff);
    query.bindValue(":vl", _sBillData.dVl);
    query.bindValue(":taxes", _sBillData.dTaxeRate);
    query.bindValue(":costs", _sBillData.dCosts);
    query.bindValue(":maxae", _sBillData.u32MaxAE);
    query.bindValue(":monthgap", _sBillData.u8MonthGap);
    query.bindValue(":billterm", _sBillData.sBillTerm);
    query.bindValue(":tva", _sBillData.bIsTVA);

    // Execute the query when all datas are filled
    if (!query.exec()) {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << query.lastError().text();
#endif
        qDatabase.rollback();
        return _bResult;
    }

    _bResult = qDatabase.commit();
    return _bResult;
}

bool Driver_SQL::deleteBill(uint16_t _u16Year, uint8_t _u8Month)
{
    bool _bResult = false;
    QSqlQuery _qQuery(qDatabase);

    // Prepare the query to delete an element by date
    _qQuery.prepare(QUERY_DELETE_BILL);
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

sBillData Driver_SQL::getBillFromGivenDate(uint16_t _u16Year, uint8_t _u8Month)
{
    sBillData _sResult;
    QSqlQuery _qQuery;

    memset(&_sResult, 0, sizeof(_sResult));

    // Prepare the query to ask months
    _qQuery.prepare(QUERY_GET_BILL_FROM_DATE);
    _qQuery.bindValue(":year", _u16Year);
    _qQuery.bindValue(":month", _u8Month);

    if (!_qQuery.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        return _sResult;
    }

    // While there are months in this year in the database, continue
    while (_qQuery.next())
    {
        _sResult.u16Year = _qQuery.value("Year").toUInt();
        _sResult.u8Month = _qQuery.value("Month").toUInt();
        _sResult.dWorkDays = _qQuery.value("WorkDays").toDouble();
        _sResult.u16TJM = _qQuery.value("TJM").toUInt();
        _sResult.u32TotalMonth = _qQuery.value("TotalMonth").toUInt();
        _sResult.dDaysListMorning = _qQuery.value("DaysListMorning").toDouble();
        _sResult.dDaysListAfternoon = _qQuery.value("DaysListAfternoon").toDouble();
        _sResult.dUrsaff = _qQuery.value("URSAFF").toDouble();
        _sResult.dVl = _qQuery.value("VersementLib").toDouble();
        _sResult.dTaxeRate = _qQuery.value("Taxes").toDouble();
        _sResult.dCosts = _qQuery.value("Costs").toDouble();
        _sResult.u32MaxAE = _qQuery.value("MaxAE").toUInt();
        _sResult.u8MonthGap = _qQuery.value("MonthGap").toUInt();
        _sResult.sBillTerm = _qQuery.value("BillTerm").toString();
        _sResult.bIsTVA = _qQuery.value("TVA").toBool();
    }

    return _sResult;
}

bool Driver_SQL::getBillsFromGivenDateAndGap(uint16_t _u16Year, uint8_t _u8Month, QList<sBillData>& _qListData)
{
    bool _bResult = false;
    uint32_t _u32TotalMonth = 0;
    sBillData _sUserBillData;
    QSqlQuery _qQuery;
    uint8_t _u8MonthDelta = _u8Month + NB_MONTH_IN_YEAR;

    memset(&_sUserBillData, 0, sizeof(_sUserBillData));

    // Months paid early in the year can come from the work of the previous year
    if(_u8Month <= MAX_BILL_TERM_MONTHS)
    {
        _qQuery.prepare(QUERY_GET_BILL_FROM_DATE_LAST_AND_GAP);
        _qQuery.bindValue(":year", _u16Year);
        _qQuery.bindValue(":sumMonthMonthGap", _u8Month);
        _qQuery.bindValue(":sumMonthMonthGapLastYear", _u8MonthDelta);
        _qQuery.bindValue(":lastyear", (_u16Year - 1));
    }
    else
    {
        _qQuery.prepare(QUERY_GET_BILL_FROM_DATE_AND_GAP);
        _qQuery.bindValue(":year", _u16Year);
        _qQuery.bindValue(":sumMonthMonthGap", _u8Month);
    }

    if (!_qQuery.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        return _bResult;
    }

    // While there are months in this year in the database, continue
    while (_qQuery.next())
    {
        _sUserBillData.u16Year = _qQuery.value("Year").toUInt();
        _sUserBillData.u8Month = _qQuery.value("Month").toUInt();
        _sUserBillData.dWorkDays = _qQuery.value("WorkDays").toDouble();
        _sUserBillData.u16TJM = _qQuery.value("TJM").toUInt();
        _sUserBillData.u32TotalMonth = _qQuery.value("TotalMonth").toUInt();
        _sUserBillData.dDaysListMorning = _qQuery.value("DaysListMorning").toDouble();
        _sUserBillData.dDaysListAfternoon = _qQuery.value("DaysListAfternoon").toDouble();
        _sUserBillData.dUrsaff = _qQuery.value("URSAFF").toDouble();
        _sUserBillData.dVl = _qQuery.value("VersementLib").toDouble();
        _sUserBillData.dTaxeRate = _qQuery.value("Taxes").toDouble();
        _sUserBillData.dCosts = _qQuery.value("Costs").toDouble();
        _sUserBillData.u32MaxAE = _qQuery.value("MaxAE").toUInt();
        _sUserBillData.u8MonthGap = _qQuery.value("MonthGap").toUInt();
        _sUserBillData.sBillTerm = _qQuery.value("BillTerm").toString();
        _sUserBillData.bIsTVA = _qQuery.value("TVA").toBool();

        _u32TotalMonth += _sUserBillData.u32TotalMonth;

        _qListData.append(_sUserBillData);
    }

    // If this month is "empty"
    if(_u32TotalMonth == 0)
    {
        return _bResult;
    }

    _bResult = true;
    return _bResult;
}

QSet<uint16_t> Driver_SQL::getUniqueYears(void)
{
    QSqlQuery _qQuery;
    QSet<uint16_t> _qSetYears;

    // Send the query to get the year
    if (!_qQuery.exec(QUERY_DISTINCT_YEARS))
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        return _qSetYears;
    }

    // While there is year in the database, continue
    while (_qQuery.next())
    {
        uint16_t _u16Year = _qQuery.value(0).toInt();
        _qSetYears.insert(_u16Year);
    }

    return _qSetYears;
}

QSet<uint8_t> Driver_SQL::getMonthsForYear(uint16_t _u16Year)
{
    QSet<uint8_t> _qSetMonths;
    QSqlQuery _qQuery;

    // Prepare the query to ask months
    _qQuery.prepare(QUERY_DISTINCT_MONTHS_BY_YEAR);
    _qQuery.bindValue(":year", _u16Year);

    if (!_qQuery.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        return _qSetMonths;
    }

    // While there are months in this year in the database, continue
    while (_qQuery.next())
    {
        uint8_t _u8Month = _qQuery.value(0).toInt();
        _qSetMonths.insert(_u8Month);
    }

    return _qSetMonths;
}

uint32_t Driver_SQL::getTotalCAForYear(uint16_t _u16Year)
{
    uint32_t _u32Result = 0;
    QSqlQuery _qQuery;

    // Prepare the query to ask months
    _qQuery.prepare(QUERY_TOTAL_CA_FOR_YEAR);
    _qQuery.bindValue(":year", _u16Year);

    if (!_qQuery.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        return _u32Result;
    }

    // While there are months in this year in the database, continue
    while (_qQuery.next())
    {
        _u32Result = _qQuery.value(0).toInt();
    }

    return _u32Result;
}

uint32_t Driver_SQL::getTotalCAForYearExceptMonth(uint16_t _u16Year, uint8_t _u8Month)
{
    uint32_t _u32Result = 0;
    QSqlQuery _qQuery;

    _qQuery.prepare(QUERY_TOTAL_CA_FOR_YEAR_EXCEPT_MONTH);
    _qQuery.bindValue(":year", _u16Year);
    _qQuery.bindValue(":month", _u8Month);

    if (!_qQuery.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        return _u32Result;
    }

    if (_qQuery.next())
    {
        _u32Result = _qQuery.value(0).toUInt();
    }

    return _u32Result;
}

double Driver_SQL::getMaxTaxeRateForYear(uint16_t _u16Year)
{
    double _dResult = 0.0;
    QSqlQuery _qQuery;

    // Prepare the query to ask months
    _qQuery.prepare(QUERY_MAX_TAXE_RATE_YEAR);
    _qQuery.bindValue(":year", _u16Year);

    if (!_qQuery.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        return _dResult;
    }

    // While there are months in this year in the database, continue
    while (_qQuery.next())
    {
        _dResult = _qQuery.value(0).toDouble();
    }

    return _dResult;
}

void Driver_SQL::setTaxeRateForAllMonthsInYear(uint16_t _u16Year, double _dTaxeRate)
{
    QSqlQuery _qQueryMonths;
    QSqlQuery _qQuerySetTaxes;

    // Prepare the query to ask months
    _qQueryMonths.prepare(QUERY_DISTINCT_MONTHS_BY_YEAR);
    _qQueryMonths.bindValue(":year", _u16Year);

    if (!_qQueryMonths.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQueryMonths.lastError().text();
#endif
        return;
    }

    // While there are months in this year in the database, continue
    while (_qQueryMonths.next())
    {
        uint8_t _u8Month = _qQueryMonths.value(0).toInt();

        // Update the taxe rate for this month of this year
        _qQuerySetTaxes.prepare(QUERY_UPDATE_TAXE_RATE);
        _qQuerySetTaxes.bindValue(":taxes", _dTaxeRate);
        _qQuerySetTaxes.bindValue(":year", _u16Year);
        _qQuerySetTaxes.bindValue(":month", _u8Month);

        if (!_qQuerySetTaxes.exec())
        {
#ifdef QT_DEBUG
            qDebug() << "Query execution error:" << _qQuerySetTaxes.lastError().text();
#endif
        }
    }
}

uint32_t Driver_SQL::getTotalMonthByYearAndGap(uint16_t _u16Year)
{
    uint32_t _u32TotalMonthSum = 0;
    QSqlQuery _qQuery;

    // Prepare the query to ask months
    _qQuery.prepare(QUERY_TOTALMONTH_YEAR_GAP);
    _qQuery.bindValue(":year", _u16Year);
    _qQuery.bindValue(":previousYear", (_u16Year - 1));
    _qQuery.bindValue(":monthsInYear", NB_MONTH_IN_YEAR);

    if (!_qQuery.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        return _u32TotalMonthSum;
    }

    // While there are months in this year in the database, continue
    while (_qQuery.next())
    {
        _u32TotalMonthSum = _qQuery.value(0).toDouble();
    }

    return _u32TotalMonthSum;
}

double Driver_SQL::getTotalDaysByYearAndGap(uint16_t _u16Year)
{
    double _dTotalDaysSum = 0;
    QSqlQuery _qQuery;

    // Prepare the query to ask months
    _qQuery.prepare(QUERY_TOTALDAYS_YEAR_GAP);
    _qQuery.bindValue(":year", _u16Year);
    _qQuery.bindValue(":previousYear", (_u16Year - 1));
    _qQuery.bindValue(":monthsInYear", NB_MONTH_IN_YEAR);

    if (!_qQuery.exec())
    {
#ifdef QT_DEBUG
        qDebug() << "Query execution error:" << _qQuery.lastError().text();
#endif
        return _dTotalDaysSum;
    }

    // While there are months in this year in the database, continue
    while (_qQuery.next())
    {
        _dTotalDaysSum = _qQuery.value(0).toDouble();
    }

    return _dTotalDaysSum;
}
