cmake_minimum_required(VERSION 3.22)
project(Praktika LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql REQUIRED)

add_executable(Praktika
    main.cpp
    mainwindow.cpp mainwindow.h mainwindow.ui
    login_dialog.cpp login_dialog.h
    studentsdialog.h studentsdialog.cpp studentsdialog.ui
    teachersdialog.h teachersdialog.cpp teachersdialog.ui
    groupsdialog.h groupsdialog.cpp groupsdialog.ui
    subjectsdialog.h subjectsdialog.cpp subjectsdialog.ui
    gradesdialog.h gradesdialog.cpp gradesdialog.ui
    graderecord.h
    database.h database.cpp

)

target_link_libraries(Praktika PRIVATE Qt6::Widgets Qt6::Sql)
