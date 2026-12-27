#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QVector>
#include "../core/StudentManager.h"

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    StudentManager manager;
    QTableWidget* table;
    QLabel *totalValue, *averageValue, *topValue, *departmentValue, *statusLabel;
    QLineEdit* searchEdit;
    QComboBox* searchMode;
    bool darkMode;

    void buildUi();
    void refreshTable(const QVector<Student>& students);
    void refreshDashboard();
    void setTheme(bool dark);
    void showAll();
    void addStudent();
    void editStudent();
    void deleteStudent();
    void searchStudents();
    void criteriaSearch(bool filterOnly);
    void sortStudents();
    void visualizeSorting();
    void measurePerformance();
    void saveData();
    void loadData();
    void generateTestCases();
    void setStatus(const QString& message);
};

#endif // MAINWINDOW_H
