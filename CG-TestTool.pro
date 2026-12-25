QT       += core gui serialport concurrent sql printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    asmwidget.cpp \
    calwidget.cpp \
    cn200widget.cpp \
    codehighlighter.cpp \
    compared_asm.cpp \
    comwidget.cpp \
    controlwidget.cpp \
    excel.cpp \
    excelworker.cpp \
    externtool.cpp \
    fastplaintextedit.cpp \
    fileoperation.cpp \
    main.cpp \
    masterwidget.cpp \
    mrk3link.cpp \
    otherwidget.cpp \
    prinwdiget.cpp \
    projectcardwidget.cpp \
    projectlistwidget.cpp \
    qcustomplot.cpp \
    searchkuwidget.cpp \
    serialworker.cpp \
    si3933widget.cpp \
    sqlitedb.cpp \
    testfilewidget.cpp \
    ulpkdulp.cpp \
    updatawidget.cpp \
    widget.cpp

HEADERS += \
    Variable.h \
    asmwidget.h \
    calwidget.h \
    cn200widget.h \
    codehighlighter.h \
    compared_asm.h \
    comwidget.h \
    controlwidget.h \
    excelworker.h \
    externtool.h \
    fastplaintextedit.h \
    fileoperation.h \
    masterwidget.h \
    mrk3link.h \
    otherwidget.h \
    prinwdiget.h \
    projectcardwidget.h \
    projectlistwidget.h \
    qcustomplot.h \
    searchkuwidget.h \
    serialworker.h \
    si3933widget.h \
    sqlitedb.h \
    testfilewidget.h \
    ulpkdulp.h \
    updatawidget.h \
    widget.h

# QXlsx代码应用于Qt项目中
QXLSX_PARENTPATH=./QXlsx/         # ./当前工程目录路径 指定QXlsx
QXLSX_HEADERPATH=./QXlsx/header/  # ./当前工程目录路径 指定header文件
QXLSX_SOURCEPATH=./QXlsx/source/  # ./当前工程目录路径 指定source文件
include(./QXlsx/QXlsx.pri)        # ./当前工程目录路径 库的项目包含文件（.pri 文件）

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


RESOURCES += \
    KUPNG.qrc

DISTFILES += \
    ico/root.ico
