#ifndef SQL_QUERIES_H
#define SQL_QUERIES_H

constexpr const char * QUERY_CREATE_TABLE_BILLING = "CREATE TABLE IF NOT EXISTS Billing ("
    "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
    "Month INTEGER, "
    "Year INTEGER, "
    "WorkDays INTEGER, "
    "TJM INTEGER, "
    "TotalMonth INTEGER, "
    "DaysListMorning INTEGER, "
    "DaysListAfternoon INTEGER, "
    "URSAFF INTEGER, "
    "VersementLib INTEGER, "
    "Taxes INTEGER, "
    "Costs INTEGER, "
    "MaxAE INTEGER, "
    "MonthGap INTEGER, "
    "BillTerm TEXT, "
    "TVA INTEGER "
    ");";

constexpr const char * QUERY_ADD_BILL = "INSERT INTO Billing (Month, Year, WorkDays, TJM, TotalMonth, DaysListMorning, DaysListAfternoon, URSAFF, VersementLib, Taxes, Costs, MaxAE, MonthGap, BillTerm, TVA) "
    "VALUES (:month, :year, :workdays, :tjm, :totalmonth, :dayslistmorning, :dayslistafternoon, :ursaff, :vl, :taxes, :costs, :maxae, :monthgap, :billterm, :tva)";

constexpr const char * QUERY_DELETE_BILL = "DELETE FROM Billing WHERE Year = :year AND Month = :month";
constexpr const char * QUERY_GET_BILL_FROM_DATE = "SELECT * FROM Billing WHERE Month = :month AND Year = :year";
constexpr const char * QUERY_GET_BILL_FROM_DATE_AND_GAP = "SELECT * FROM Billing WHERE Month + MonthGap = :sumMonthMonthGap AND Year = :year";
constexpr const char * QUERY_GET_BILL_FROM_DATE_LAST_AND_GAP = "SELECT * FROM Billing "
    "WHERE ((Month + MonthGap = :sumMonthMonthGap AND Year = :year) "
    "OR (Month + MonthGap = :sumMonthMonthGapLastYear AND Year = :lastyear))";
constexpr const char * QUERY_DISTINCT_YEARS = "SELECT DISTINCT Year FROM Billing";
constexpr const char * QUERY_DISTINCT_MONTHS_BY_YEAR = "SELECT DISTINCT Month FROM Billing WHERE Year = :year";
constexpr const char * QUERY_TOTAL_CA_FOR_YEAR = "SELECT SUM(TotalMonth) FROM Billing WHERE Year = :year";
constexpr const char * QUERY_TOTAL_CA_FOR_YEAR_EXCEPT_MONTH = "SELECT SUM(TotalMonth) FROM Billing WHERE Year = :year AND Month != :month";
constexpr const char * QUERY_MAX_TAXE_RATE_YEAR = "SELECT MAX(Taxes) FROM Billing WHERE Year = :year";
constexpr const char * QUERY_UPDATE_TAXE_RATE = "UPDATE Billing SET Taxes = :taxes WHERE Year = :year AND Month = :month";
constexpr const char * QUERY_TOTALMONTH_YEAR_GAP = "SELECT SUM(TotalMonth) FROM Billing "
    "WHERE (Year = :year AND (Month + MonthGap) <= :monthsInYear) OR (Year = :previousYear AND (Month + MonthGap) > :monthsInYear)";
constexpr const char * QUERY_TOTALDAYS_YEAR_GAP = "SELECT SUM(WorkDays) FROM Billing "
    "WHERE (Year = :year AND (Month + MonthGap) <= :monthsInYear) OR (Year = :previousYear AND (Month + MonthGap) > :monthsInYear)";

#endif // SQL_QUERIES_H
