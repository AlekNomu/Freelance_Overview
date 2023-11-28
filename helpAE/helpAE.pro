QT       += sql core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

include(third_party/qtxlsx/QXlsx/QXlsx.pri)

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Controllers/controller_activities.cpp \
    Controllers/controller_billing.cpp \
    Controllers/controller_menubar.cpp \
    Drivers/converttoexcel.cpp \
    Drivers/converttoword.cpp \
    Drivers/driver_excel.cpp \
    Drivers/driver_sql.cpp \
    Drivers/driver_word.cpp \
    Modeldatas/md_user_infos.cpp \
    Src/main.cpp \
    Src/mainwindow.cpp \

HEADERS += \
    Controllers/controller_activities.h \
    Controllers/controller_billing.h \
    Controllers/controller_menubar.h \
    Drivers/converttoexcel.h \
    Drivers/converttoword.h \
    Drivers/driver_excel.h \
    Drivers/driver_sql.h \
    Drivers/driver_word.h \
    Inc/mainwindow.h \
    Modeldatas/md_user_infos.h \
    Utils/common.h \
    Utils/sql_queries.h \
    Utils/text_utils.h \

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    ressources.qrc

DISTFILES += \
    Utils/billing_template.docx \
    Utils/convertWord.py \
    Utils/python-req.bat \
    Utils/requirements.txt \
