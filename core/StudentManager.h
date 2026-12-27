#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include "../models/Student.h"
#include <QString>
#include <QVector>
#include <QElapsedTimer>

class StudentManager {
public:
    StudentManager();
    ~StudentManager();

    Student* head() const { return m_head; }
    int count() const;
    bool addStudent(const Student& data, QString* error = nullptr);
    bool updateStudent(int id, const Student& data, QString* error = nullptr);
    bool deleteStudent(int id, QString* error = nullptr);
    Student* findById(int id) const;
    QVector<Student> allStudents() const;
    QVector<Student> searchByPartialName(const QString& text) const;
    QVector<Student> searchByCriteria(float minGpa, float maxGpa, int minAge, int maxAge) const;
    QVector<Student> filterStudents(float minGpa, float maxGpa, int minAge, int maxAge) const;
    bool sortStudents(int criteria, bool ascending, QString* error = nullptr);
    double measureSortingPerformance();
    bool generateTestCases(int amount, QString* error = nullptr);
    bool saveToFile(const QString& path, QString* error = nullptr) const;
    bool loadFromFile(const QString& path, QString* error = nullptr);
    void clear();

private:
    Student* m_head;
    bool idExists(int id, int exceptId = -1) const;
    static bool comesAfter(const Student* a, const Student* b, int criteria, bool ascending);
};

#endif // STUDENTMANAGER_H
