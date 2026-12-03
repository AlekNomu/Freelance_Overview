#ifndef TEXT_UTILS_H
#define TEXT_UTILS_H

// Text for application
constexpr const char * TEXT_APP_TITLE = "Freelance Overview";

// Texts for mainWindow
constexpr const char * TEXT_ABOUT = "About ...";
constexpr const char * TEXT_ABOUT_PAR = "Outils de génération de facture et Excel pour les AE\n\nAlek's Company using only\n\nCopyright 2022, Nomu's production\n\nThe program is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.";
constexpr const char * TEXT_HOW_TO_USE = "How to use";
constexpr const char * TEXT_HOW_TO_USE_PAR = "Il faut installer python et ajouter PYTHONPATH avec le chemin vers votre interpréteur python dans vos variables d'environnements. Il faut aussi les librairies python : docx & docx2pdf";
constexpr const char * TEXT_ERROR = "Erreur";
constexpr const char * TEXT_FILE_DONT_EXIST = "Le fichier n'existe pas.";
constexpr const char * TEXT_FILE_EXIST = "Le fichier existe déjà.";
constexpr const char * TEXT_NO_DATA_FOR_MONTH = "Il n'y a pas de données pour ce mois-ci.";
constexpr const char * TEXT_NO_PYTHON = "Votre python est mal configuré ou non installé.";
constexpr const char * TEXT_WRONG_DATA = "Données incohérentes";
constexpr const char * TEXT_WRONG_DATA_LONG = "Les données sont incorrectes.";
constexpr const char * TEXT_NO_DATA_SET = "Aucune information n'a été entrée auparavant.";
constexpr const char * TEXT_NO = "Non";
constexpr const char * TEXT_YES = "Oui";
constexpr const char * TEXT_SUCCESS = "Succès";
constexpr const char * TEXT_OPEN_FILE = "Voulez-vous ouvrir le fichier ?";
constexpr const char * TEXT_HYPHEN = "-";
constexpr const char * TEXT_SELECT_FOLDER = "Sélectionnez un dossier";
constexpr const char * TEXT_SELECT = "Sélectionner";
constexpr const char * TEXT_CANCEL = "Annuler";
constexpr const char * TEXT_FOLDER_SELECTED = "Dossier selectionné";
constexpr const char * TEXT_PATH_SELECTED = "Le chemin choisi est : ";
constexpr const char * TEXT_FOLDERPATH = "folderPath";
constexpr const char * TEXT_DAYS = "jour(s)";
constexpr const char * TEXT_EUROS = "€";
constexpr const char * TEXT_MORNING = "Matin";
constexpr const char * TEXT_AFTERNOON = "Après-midi";
constexpr const char * TEXT_OVERVIEW = "Overview ";
constexpr const char * TEXT_CA = "C.A.";
constexpr const char * TEXT_VL = "Versement Libératoire";
constexpr const char * TEXT_MEAN = "Moyenne";
constexpr const char * TEXT_URSAFF = "URSAFF";
constexpr const char * TEXT_TAXES = "Impôts";
constexpr const char * TEXT_COSTS = "Frais";
constexpr const char * TEXT_MAX_CA = "Max C.A.";
constexpr const char * TEXT_QUARTER = "Trimestre ";
constexpr const char * TEXT_DAYS_TOTAL_IN = "Jour(s) total en ";
constexpr const char * TEXT_TOTAL_CA = "Total C.A.";
constexpr const char * TEXT_SAVE = "Sauvegarder";
constexpr const char * TEXT_USER_INFO = "Informations utilisateur";
constexpr const char * TEXT_CONFIRM = "Confirmer";
constexpr const char * TEXT_TVA = "TVA";
constexpr const char * TEXT_CONFIRM_TVA = "Votre C.A. est supérieur à 41.250€ en ajoutant ce mois, voulez-vous activer la gestion de la TVA ?";
constexpr const char * TEXT_MONTH_ALREADY_SAVED = " existe déjà, voulez-vous le remplacer ?";
constexpr const char * TEXT_DAYS_BEFORE_OVER = "Nombre de jour(s) restant(s)";
constexpr const char * TEXT_BILL_NAME = "Nom de la facture";
constexpr const char * TEXT_BILL_CHOICE = "Quel numéro de facture souhaitez-vous choisir ?";
constexpr const char * TEXT_MONTH_YEAR = "Mois_année";
constexpr const char * TEXT_NUMBER = "Nombre";
constexpr const char * TEXT_BILL_TERM = "Échéance de la facture";
constexpr const char * TEXT_EDIT_TAXE_RATE = "Éditer mon taux d'imposition";
constexpr const char * TEXT_YEAR = "Année";
constexpr const char * TEXT_TAXE_RATE = "Taux d'imposition";
constexpr const char * TEXT_END_OF_NEXT_MONTH = "À la fin du mois prochain";
constexpr const char * TEXT_DATE_CHOICE = "Choix de la date";
constexpr const char * TEXT_LOADING = "Chargement de la facture...";
constexpr const char * TEXT_TOTAL = "Total";
constexpr const char * TEXT_NET_WAGE = "Salaire net (impôts)";
constexpr const char * TEXT_NET_WAGE_VL = "Salaire net (Vers. libé.)";

// Define constants for JSON keys
constexpr const char * KEY_YEAR = "year";
constexpr const char * KEY_YEARS = "years";
constexpr const char * KEY_MOIS = "Mois";
constexpr const char * KEY_MONTHS = "months";
constexpr const char * KEY_MONTH = "month";
constexpr const char * KEY_JOURTRAVAILLES = "Jour(s) travaillé(s)";
constexpr const char * KEY_TJM = "TJM";
constexpr const char * KEY_TOTAL = "Charges totales";
constexpr const char * KEY_DAYS_LIST_MORNING = "daysWorkedMorning";
constexpr const char * KEY_DAYS_LIST_AFTERNOON = "daysWorkedAfternoon";


#endif // TEXT_UTILS_H
