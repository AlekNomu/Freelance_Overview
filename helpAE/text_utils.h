#ifndef TEXT_UTILS_H
#define TEXT_UTILS_H

#include "QStringList"

// Text for application
#define TEXT_APP_TITLE "Billing for smoll companies"

// Texts for mainWindow
#define TEXT_ABOUT "About ..."
#define TEXT_ABOUT_PAR "Outils de génération de facture et Excel pour les AE\n\nAlek's Company using only\n\nCopyright 2022, Nomu's production\n\nThe program is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE."
#define TEXT_HOW_TO_USE "How to use"
#define TEXT_HOW_TO_USE_PAR "Il faut installer python et ajouter PYTHONPATH avec le chemin vers votre interpréteur python dans vos variables d'environnements. Il faut aussi les librairies python : docx & docx2pdf"
#define TEXT_ERROR "Erreur"
#define TEXT_FILE_DONT_EXIST "Le fichier n'existe pas."
#define TEXT_YEAR_NOT_FILLED "Cette année n'a jamais été remplie."
#define TEXT_MONTH_NOT_FILLED "Ce mois n'a jamais été rempli pour cette année là."
#define TEXT_NO_DATA_FOR_MONTH "Il n'y a pas de données pour ce mois-ci."
#define TEXT_NO_PYTHON "Votre python est mal configuré ou non installé."
#define TEXT_WRONG_DATA "Données incohérentes"
#define TEXT_WRONG_DATA_LONG "Les données sont incorrectes."
#define TEXT_NO_DATA_SET "Aucune information n'a été entrée auparavant."
#define TEXT_NO "Non"
#define TEXT_YES "Oui"
#define TEXT_SUCCESS "Succès"
#define TEXT_OPEN_FILE "Voulez-vous ouvrir le fichier ?"
#define TEXT_HYPHEN "-"
#define TEXT_SELECT_FOLDER "Sélectionnez un dossier"
#define TEXT_SELECT "Sélectionner"
#define TEXT_CANCEL "Annuler"
#define TEXT_FOLDER_SELECTED "Dossier selectionné"
#define TEXT_PATH_SELECTED "Le chemin choisi est : "
#define TEXT_FOLDERPATH "folderPath"
#define TEXT_DAYS "jour(s)"
#define TEXT_EUROS "€"
#define TEXT_MORNING "Matin"
#define TEXT_AFTERNOON "Après-midi"
#define TEXT_OVERVIEW "Overview"
#define TEXT_CA "C.A."
#define TEXT_NET_VL "Net VL"
#define TEXT_VL "Versement Libératoire"
#define TEXT_NORMAL "Normal"
#define TEXT_MEAN "Moyenne"
#define TEXT_URSAFF "URSAFF"
#define TEXT_TAXES "Impots"
#define TEXT_COSTS "Frais"
#define TEXT_MAX_CA "Max C.A."
#define TEXT_NET "Net"
#define TEXT_QUARTER "Trimestre "
#define TEXT_DAYS_TOTAL_IN "Jour(s) total en "
#define TEXT_TOTAL_CA "Total C.A."
#define TEXT_SAVE "Sauvegarder"
#define TEXT_CANCEL "Annuler"
#define TEXT_USER_INFO "Informations utilisateur"

// Define constants for JSON keys
#define KEY_ANNEE "Année"
#define KEY_YEAR "year"
#define KEY_YEARS "years"
#define KEY_MOIS "Mois"
#define KEY_MONTHS "months"
#define KEY_MONTH "month"
#define KEY_JOURTRAVAILLES "Jour(s) travaillé(s)"
#define KEY_WORKDAYS "workdays"
#define KEY_TJM "TJM"
#define KEY_TOTAL "Total"
#define KEY_DAYS_LIST_MORNING "daysWorkedMorning"
#define KEY_DAYS_LIST_AFTERNOON "daysWorkedAfternoon"

#define FIRST_DAY_IN_MONTH (1)
#define WEEK_END_DAY (6)

const QStringList MONTH_NAMES_EN = {
    "Janvier", "Février", "Mars", "Avril", "Mai", "Juin", "Juillet", "Août", "Septembre", "Octobre", "Novembre", "Décembre"
};


#endif // TEXT_UTILS_H
