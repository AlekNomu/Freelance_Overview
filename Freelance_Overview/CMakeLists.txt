cmake_minimum_required(VERSION 3.21)

project(FreelanceOverview
    VERSION 3.1
    DESCRIPTION "Time tracking, invoices and income overview for French auto-entrepreneurs"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
# mainwindow.ui lives at the project root, while ui_mainwindow.h is included from Application/*
set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR})

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Widgets Sql)
qt_standard_project_setup()

# ---------------------------------------------------------------- QXlsx (bundled)
add_subdirectory(third_party/qtxlsx/QXlsx EXCLUDE_FROM_ALL)

# ---------------------------------------------------------------- Core (no UI)
# Billing calculations and the SQLite driver: shared by the app and the unit tests.
add_library(freelance_core STATIC
    Application/Core/billing_calc.cpp
    Application/Core/billing_calc.h
    Application/Drivers/driver_sql.cpp
    Application/Drivers/driver_sql.h
    Application/Utils/common.h
    Application/Utils/sql_queries.h
)

target_include_directories(freelance_core PUBLIC
    Application/Core
    Application/Drivers
    Application/Utils
)

target_link_libraries(freelance_core PUBLIC
    Qt6::Core
    Qt6::Sql
)

# ---------------------------------------------------------------- Application
set(APP_SOURCES
    Application/Controllers/controller_activities.cpp
    Application/Controllers/controller_activities.h
    Application/Controllers/controller_billing.cpp
    Application/Controllers/controller_billing.h
    Application/Controllers/controller_menubar.cpp
    Application/Controllers/controller_menubar.h
    Application/Drivers/driver_excel.cpp
    Application/Drivers/driver_excel.h
    Application/Drivers/driver_word.cpp
    Application/Drivers/driver_word.h
    Application/Inc/mainwindow.h
    Application/Managers/mgt_modeldata.cpp
    Application/Managers/mgt_modeldata.hpp
    Application/Modeldatas/md_bill.cpp
    Application/Modeldatas/md_bill.h
    Application/Modeldatas/md_user_infos.cpp
    Application/Modeldatas/md_user_infos.h
    Application/Objects/absmodeldata.cpp
    Application/Objects/absmodeldata.hpp
    Application/Src/main.cpp
    Application/Src/mainwindow.cpp
    Application/Utils/text_utils.h
    mainwindow.ui
    ressources.qrc
)

qt_add_executable(Freelance_Overview WIN32 ${APP_SOURCES})

target_include_directories(Freelance_Overview PRIVATE
    Application/Controllers
    Application/Drivers
    Application/Inc
    Application/Managers
    Application/Modeldatas
    Application/Objects
    Application/Src
    Application/Utils
)

target_link_libraries(Freelance_Overview PRIVATE
    freelance_core
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    QXlsx::QXlsx
)

# ---------------------------------------------------------------- Runtime files
# The invoice generator looks for these files next to the executable.
set(APP_EXTERNAL_FILES
    Externals/billing_template.docx
    Externals/billing_tva_template.docx
    Externals/convertWord.py
    Externals/requirements.txt
    Externals/python-req.bat
)

foreach(_file IN LISTS APP_EXTERNAL_FILES)
    add_custom_command(TARGET Freelance_Overview POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${CMAKE_CURRENT_SOURCE_DIR}/${_file} $<TARGET_FILE_DIR:Freelance_Overview>
        VERBATIM
    )
endforeach()

# ---------------------------------------------------------------- Deploy folder
# `cmake --build <build-dir> --target deploy` creates <build-dir>/deploy with the
# executable, the Qt runtime (windeployqt) and the external files: the folder to
# package with Inno Setup (Freelance_Overview_setup.iss).
if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${QT6_INSTALL_PREFIX}/bin" "${Qt6_DIR}/../../../bin")
    set(DEPLOY_DIR ${CMAKE_BINARY_DIR}/deploy)

    set(_deploy_copy_commands)
    foreach(_file IN LISTS APP_EXTERNAL_FILES)
        list(APPEND _deploy_copy_commands
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/${_file} ${DEPLOY_DIR})
    endforeach()

    add_custom_target(deploy
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${DEPLOY_DIR}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${DEPLOY_DIR}
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:Freelance_Overview> ${DEPLOY_DIR}
        COMMAND ${WINDEPLOYQT_EXECUTABLE} --release --no-translations --compiler-runtime
                ${DEPLOY_DIR}/$<TARGET_FILE_NAME:Freelance_Overview>
        ${_deploy_copy_commands}
        DEPENDS Freelance_Overview
        COMMENT "Creating the deploy folder in ${DEPLOY_DIR}"
        VERBATIM
    )
endif()

# ---------------------------------------------------------------- Unit tests
option(FREELANCE_BUILD_TESTS "Build the GoogleTest unit tests" ON)

if(FREELANCE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
