QT += core gui widgets network sql

TEMPLATE = app
TARGET = SmartClassroom
CONFIG += c++17 strict_c++

INCLUDEPATH += $$PWD/src

SOURCES += \
    src/main.cpp \
    src/ui/MainWindow.cpp

HEADERS += \
    src/ui/MainWindow.h

FORMS += \
    src/ui/MainWindow.ui

RESOURCES += resources/styles.qrc
