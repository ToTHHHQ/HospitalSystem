cmake_minimum_required(VERSION 3.19)
project(HospitalSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)
qt_standard_project_setup()

qt_add_executable(HospitalSystem WIN32
    main.cpp
    dbmanager.cpp dbmanager.h
    loginwindow.cpp loginwindow.h
    mainwindow.cpp mainwindow.h
    patientpage.cpp patientpage.h
    patientdialog.cpp patientdialog.h
    delegates.cpp delegates.h
)

target_link_libraries(HospitalSystem PRIVATE Qt6::Widgets Qt6::Sql)

