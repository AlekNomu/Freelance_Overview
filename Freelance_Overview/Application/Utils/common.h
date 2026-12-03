#ifndef COMMON_H
#define COMMON_H

/************ Includes ************/
#include <QString>

/************ Defines ************/
#define NB_DAYS_IN_WEEK (7)
#define NB_MONTH_IN_YEAR (12)
#define NB_QUARTERS_IN_YEAR (4)
#define NB_MONTHS_IN_QUARTER (NB_MONTH_IN_YEAR / NB_QUARTERS_IN_YEAR)
#define FIRST_DAY_IN_MONTH (1)
#define WEEK_END_DAY (6)
#define YEAR_TO_SHOW (16)
#define MIN_YEAR (2020)
#define MAX_DAYS_IN_MONTH (31)
#define MIN_DAYS_IN_MONTH (1)

#define CA_MAX_BEFORE_TVA (39100)
#define CA_MAX_TVA_YEAR_N1 (36800)

/************ Const datas ************/
const QString asMonth[12] = {"Janvier", "Février", "Mars", "Avril", "Mai", "Juin", "Juillet", "Août", "Septembre", "Octobre", "Novembre", "Décembre"};
const QString asDay[7] = {"Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi", "Dimanche"};


#endif // COMMON_H
