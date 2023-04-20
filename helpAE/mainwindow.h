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

    void on_lineEdit_WorkDays_editingFinished();

    void on_lineEdit_TJM_editingFinished();

    void about(void);
    void how_to_use(void);

    void on_jsonToExcel_button_released();

    void on_comboBox_currentIndexChanged(int index);

    void on_BillingPDF_button_released();

    void on_listView_indexesMoved(const QModelIndexList &indexes);

    void on_lineEdit_year_textEdited(const QString &arg1);

private:
    bool verifyData(void);
    void init(void);
    void setListView(uint16_t _u16Year, uint8_t _u8Month);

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
    uint8_t u8Month;
    sDataForJson strDataJson;
};
#endif // MAINWINDOW_H
