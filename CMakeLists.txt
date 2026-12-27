cmake_minimum_required(VERSION 3.16)
project(StudentManagementSystem LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
add_executable(StudentManagementSystem
    main.cpp
    models/Student.h
    core/StudentManager.h core/StudentManager.cpp
    ui/MainWindow.h ui/MainWindow.cpp
)
target_link_libraries(StudentManagementSystem PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
