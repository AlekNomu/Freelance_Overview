#ifndef SQL_QUERIES_H
#define SQL_QUERIES_H

#define QUERY_CREATE_TABLE_BILLING "CREATE TABLE IF NOT EXISTS Billing (" \
    "ID INTEGER PRIMARY KEY AUTOINCREMENT, " \
    "Month INTEGER, " \
    "Year INTEGER, " \
    "WorkDays INTEGER, " \
    "TJM INTEGER, " \
    "DaysListMorning INTEGER, " \
    "DaysListAfternoon INTEGER, " \
    "MonthGap INTEGER, " \
    "TVA INTEGER " \
    ");"


#define QUERY_ADD_BILL "INSERT INTO Billing (Month, Year, WorkDays, TJM, DaysListMorning, DaysListAfternoon, MonthGap, TVA) " \
                            "VALUES (:month, :year, :workdays, :tjm, :dayslistmorning, :dayslistafternoon, :monthgap, :tva)"

#define QUERY_DELETE_BILL_BY_REF "DELETE FROM Billing WHERE Year = :year AND Month = :month"



                            
#define QUERY_NB_NOTEBOOK_TYPE "SELECT COUNT(*) FROM Carnets WHERE Annee = :year AND TypeCarnet = :typeCarnet"
#define QUERY_DISTINCT_YEARS "SELECT DISTINCT Annee FROM Carnets"
#define QUERY_DISTINCT_MONTHS_BY_YEAR "SELECT DISTINCT Mois FROM Carnets WHERE Annee = :year"
#define QUERY_GET_DATA_BY_DATE "SELECT Mois, Annee, TypeCarnet, NomClient, PrixCarnet, Charge1, Charge2, Charge3, Charge4, Charge5, Charge6, Charge7, Charge8, Charge9, Charge10, Charge11, Charge12, Charge13, Charge14, Charge15, Charge16, Charge17, Charge18, Charge19, Charge20, Charge21, Charge22, Charge23, Charge24, Charge25, Charge26, Charge27, Charge28, Charge29, Charge30, ChargeType1, ChargeType2, ChargeType3, ChargeType4, ChargeType5, ChargeType6, ChargeType7, ChargeType8, ChargeType9, ChargeType10, ChargeType11, ChargeType12, ChargeType13, ChargeType14, ChargeType15, ChargeType16, ChargeType17, ChargeType18, ChargeType19, ChargeType20, ChargeType21, ChargeType22, ChargeType23, ChargeType24, ChargeType25, ChargeType26, ChargeType27, ChargeType28, ChargeType29, ChargeType30 " \
                               "FROM Carnets WHERE Annee = :year AND Mois = :month"
#define QUERY_NB_NOTEBOOKS_BY_MONTH "SELECT COUNT(*) FROM Carnets WHERE Annee = :year AND Mois = :month"
#define QUERY_GET_CA_FOR_MONTH "SELECT SUM(PrixCarnet) FROM Carnets WHERE Annee = :year AND Mois = :month"
#define QUERY_GET_CHARGESUB_BY_DATE "SELECT Month, Year, ChargeName, Price " \
                                    "FROM ChargeSub WHERE Year = :year AND Month = :month"
#define QUERY_GET_CHARGESSUB_FOR_MONTH "SELECT SUM(Price) FROM ChargeSub WHERE Year = :year AND Month = :month"


#endif // SQL_QUERIES_H
