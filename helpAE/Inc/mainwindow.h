#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "Controllers/controller_activities.h"
#include "Controllers/controller_billing.h"
#include "Controllers/controller_menubar.h"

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

    void on_comboBox_year1_currentIndexChanged(int index);

    void about(void);
    void how_to_use(void);
    void FolderSelectionPopup(void);
    void setInformationsPopup(void);

private:
    /********** private variables **************/
    Ui::MainWindow *ui;

    Controller_Activities oCtrlActivities;
    Controller_Billing oCtrlBilling;
    Controller_MenuBar oCtrlMenuBar;
};
#endif // MAINWINDOW_H
