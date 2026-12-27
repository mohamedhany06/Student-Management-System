QT += widgets
CONFIG += c++17
TEMPLATE = app
TARGET = StudentManagementSystem

SOURCES += \
    main.cpp \
    core/StudentManager.cpp \
    ui/MainWindow.cpp

HEADERS += \
    models/Student.h \
    core/StudentManager.h \
    ui/MainWindow.h

INCLUDEPATH += .

# The project uses Qt Widgets only; no extra Qt modules are required.
