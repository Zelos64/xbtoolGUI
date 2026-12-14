QT     += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    widgets/homewidget.cpp \
    widgets/optionwidget.cpp \
    widgets/processdialog.cpp \
    widgets/taskdialog.cpp \
    widgets/taskwidget.cpp

HEADERS += \
    appstate.h \
    mainwindow.h \
    widgets/homewidget.h \
    widgets/optionwidget.h \
    widgets/processdialog.h \
    widgets/taskdialog.h \
    widgets/taskwidget.h

FORMS +=

# CONFIG += lrelease
# CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
