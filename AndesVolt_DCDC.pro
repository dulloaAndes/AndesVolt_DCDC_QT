QT += core network serialport xml
QT -= gui

TARGET = AndesVolt_DCDC
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += main.cpp \
    lcd_enc.cpp \
    principal.cpp \
    lcd_menu.cpp \
    otros_io.cpp \
    bms_ctrl.cpp \
    dcin_ctrl.cpp \
    controlmaquina.cpp \
    analog.cpp \
    archivotexto.cpp \
    logs.cpp

HEADERS += \
    lcd_enc.h \
    principal.h \
    lcd_menu.h \
    otros_io.h \
    bms_ctrl.h \
    dcin_ctrl.h \
    controlmaquina.h \
    analog.h \
    archivotexto.h \
    logs.h


LIBS += -static
