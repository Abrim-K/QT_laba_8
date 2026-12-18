QT += core gui widgets

CONFIG += c++17
CONFIG -= app_bundle

TEMPLATE = app
TARGET = AnimationDemo

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    spinner.cpp \
    overlays.cpp

HEADERS += \
    mainwindow.h \
    spinner.h \
    overlays.h
