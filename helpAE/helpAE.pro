QT       += sql core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

include(third_party/qtxlsx/QXlsx/QXlsx.pri)

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Application/Controllers/controller_activities.cpp \
    Application/Controllers/controller_billing.cpp \
    Application/Controllers/controller_menubar.cpp \
    Application/Drivers/driver_excel.cpp \
    Application/Drivers/driver_sql.cpp \
    Application/Drivers/driver_word.cpp \
    Application/Modeldatas/md_bill.cpp \
    Application/Modeldatas/md_user_infos.cpp \
    Application/Src/main.cpp \
    Application/Src/mainwindow.cpp \
    Application/Objects/absmodeldata.cpp \
    Application/Managers/mgt_modeldata.cpp \

HEADERS += \
    Application/Controllers/controller_activities.h \
    Application/Controllers/controller_billing.h \
    Application/Controllers/controller_menubar.h \
    Application/Drivers/converttoexcel.h \
    Application/Drivers/converttoword.h \
    Application/Drivers/driver_excel.h \
    Application/Drivers/driver_sql.h \
    Application/Drivers/driver_word.h \
    Application/Inc/mainwindow.h \
    Application/Modeldatas/md_bill.h \
    Application/Modeldatas/md_user_infos.h \
    Application/Utils/common.h \
    Application/Utils/sql_queries.h \
    Application/Utils/text_utils.h \
    Application/Objects/absmodeldata.hpp \
    Application/Managers/mgt_modeldata.hpp \

INCLUDEPATH += \
    Application/Controllers \
    Application/Drivers \
    Application/Inc \
    Application/Modeldatas \
    Application/Utils \
    Application/Src \
    Application/Objects \
    Application/Managers \

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    ressources.qrc

DISTFILES += \
    Externals/billing_template.docx \
    Externals/convertWord.py \
    Externals/python-req.bat \
    Externals/requirements.txt \
