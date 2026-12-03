#ifndef COMMON_H
#define COMMON_H

/************ Includes ************/
#include <cstdint>
#include <QString>

/************ Calendar ************/
constexpr uint8_t NB_DAYS_IN_WEEK = 7;
constexpr uint8_t NB_MONTH_IN_YEAR = 12;
constexpr uint8_t NB_QUARTERS_IN_YEAR = 4;
constexpr uint8_t NB_MONTHS_IN_QUARTER = NB_MONTH_IN_YEAR / NB_QUARTERS_IN_YEAR;
constexpr uint8_t MAX_DAYS_IN_MONTH = 31;
constexpr uint8_t FIRST_DAY_IN_MONTH = 1;
constexpr uint8_t WEEK_END_DAY = 6;       /**< Saturday, in QDate::dayOfWeek() numbering */

/************ Application rules ************/
constexpr uint8_t YEAR_TO_SHOW = 16;      /**< Number of years listed in the year selectors */
constexpr uint16_t MIN_YEAR = 2020;       /**< Activities before this year are refused */
constexpr uint8_t MAX_BILL_TERM_MONTHS = 3; /**< A due date can be chosen up to 3 months after the work */

/************ 2026 thresholds for services ************/
constexpr uint32_t CA_MAX_BEFORE_TVA = 41250;  /**< VAT franchise threshold (seuil majoré) */
constexpr uint32_t CA_MAX_TVA_YEAR_N1 = 37500; /**< VAT franchise threshold (seuil de base), applied to last year */

/************ Const datas ************/
const QString asMonth[NB_MONTH_IN_YEAR] = {"Janvier", "Février", "Mars", "Avril", "Mai", "Juin", "Juillet", "Août", "Septembre", "Octobre", "Novembre", "Décembre"};
const QString asDay[NB_DAYS_IN_WEEK] = {"Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi", "Dimanche"};

#endif // COMMON_H
