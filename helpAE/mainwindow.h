#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <qstring.h>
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

    void on_lineEdit_year_editingFinished();

    void on_lineEdit_WorkDays_editingFinished();

    void on_lineEdit_TJM_editingFinished();

    void on_setData_button_released();

    void about(void);
    void how_to_use(void);

    void on_jsonToExcel_button_released();

    void on_comboBox_currentIndexChanged(int index);

    void on_BillingPDF_button_released();

private:
    bool verifyData(void);
    void init(void);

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

    parseJson oParseJson;
    convertToExcel oConvertToExcel;
    convertToWord oConvertToWord;

    QString sYear;
    QString sWorkDays;
    QString sTJM;
    sDataForJson strDataJson;
};
#endif // MAINWINDOW_H
