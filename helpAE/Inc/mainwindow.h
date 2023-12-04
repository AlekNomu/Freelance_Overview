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

    void on_generate_Excel_button_released();

    void on_monthActivity_comboBox_currentIndexChanged(int index);

    void on_BillingPDF_button_released();

    void on_selectDaysToWork_button_released();

    void on_unselectDaysToWork_button_released();

    void on_yearActicity_comboBox_currentIndexChanged(int index);

    void on_addBill_button_released();

    void on_deleteBill_button_released();

    void on_checkBox_TVA_stateChanged(int arg1);

    void on_BillTermChoice_comboBox_currentIndexChanged(int index);

    void about(void);
    void how_to_use(void);
    void FolderSelectionPopup(void);
    void setUserDatasPopup(void);
    void editBillName(void);
    void editTaxRate(void);

private:
    /********** private variables **************/
    Ui::MainWindow *ui;

    Controller_Activities oCtrlActivities;
    Controller_Billing oCtrlBilling;
    Controller_MenuBar oCtrlMenuBar;
};
#endif // MAINWINDOW_H
