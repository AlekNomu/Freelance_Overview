#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <qstring.h>
#include <QModelIndexList>
#include "parsejson.h"
#include "converttoexcel.h"
#include "converttoword.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void on_jsonToExcel_button_released();

    void on_comboBox_currentIndexChanged(int index);

    void on_BillingPDF_button_released();

    void on_selectDaysToWork_button_released();

    void on_unselectDaysToWork_button_released();

    void about(void);
    void how_to_use(void);
    void FolderSelectionPopup(void);
    void setInformationsPopup(void);

    void on_comboBox_year1_currentIndexChanged(int index);

private:
    /*
     * @brief Initialize all the datas used on this class
    */
    void init(void);
    /*
     * @brief Verify if the data given by the user are correct
     * @details It takes @strDataJson data to verify
    */
    bool verifyData(void);
    /*
     * @brief Set all the days for the current month selected
     * @details Fill the listView with elements like : "Monday 1"
     * param[in] _u16Year : Year to select
     * param[in] _u8Month : Month to select
    */
    void setTableView(uint16_t _u16Year, uint8_t _u8Month);
    /*
     * @brief Save the folder path for output files
     * param[in] _sFolderPath : folder path
    */
    void saveFolderPath(QString _sFolderPath);
    /*
     * @brief Load the folder path from settings to apply it later
     * return the folder path
    */
    QString loadFolderPath(void);
    /*
     * @brief Get all the data from the tableView
     * @details It get the data and fill the struct to apply later
    */
    void getTableData(void);
    /*
     * @brief Get all user datas (URSAFF, VL, costs etc..) to save it
     * @details It is used later for Excel + calculation
     * @param _sName : Name of the attribute
     * @param _vValue : Value of the attribute to save
    */
    void saveUserData(QString _sName, const QVariant& _vValue);
    /*
     * @brief Get all user datas saved
     * @details It is used later for Excel + calculation
     * @param _sName : Name of the attribute
     * @param _vValue : Value of the attribute to load
    */
    bool loadUserData(QString _sName,  QVariant& _vValue);

    /********** private variables **************/
    Ui::MainWindow *ui;

    // Excel message box variables
    QMessageBox msgBoxExcel;
    QPushButton * btnOptionOpenExcel;
    QPushButton * btnOptionOKExcel;
    QString sFilePathExcel;

    // PDF message box variables
    QMessageBox msgBoxPDF;
    QPushButton * btnOptionOpenPDF;
    QPushButton * btnOptionOKPDF;

    // Others classes
    parseJson oParseJson;
    convertToExcel oConvertToExcel;
    convertToWord oConvertToWord;

    // Data for our mainWindow
    QString sYear; // Year in string
    QString sTJM; // TJM in string
    uint8_t u8Month; // Month in nomber
    sDataForJson strDataJson; // Struct to store all datas
    QModelIndexList qSelectedIndexes; // Indexes selected for the ListView

    QString sFolderPath; // Folder path for output file

    double dUrsaff; // Ursaff costs in %
    double dVl; // Versement libératoire costs in %
    uint16_t u16Costs; // All costs (insurance etc ...)
    uint32_t u32MaxAE; // Max € for a year as AE
};
#endif // MAINWINDOW_H
