QT += core gui widgets network sql

TEMPLATE = app
TARGET = SmartClassroom
CONFIG += c++17 strict_c++

INCLUDEPATH += $$PWD/src

SOURCES += \
    src/main.cpp \
    src/ui/MainWindow.cpp \
    src/ui/DashboardPage.cpp

HEADERS += \
    src/ui/MainWindow.h \
    src/ui/DashboardPage.h

FORMS += \
    src/ui/MainWindow.ui \
    src/ui/DashboardPage.ui

RESOURCES += resources/styles.qrc
