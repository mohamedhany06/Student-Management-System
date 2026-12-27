#ifndef STUDENT_H
#define STUDENT_H

#include <QString>

// Each student is stored in a node of the original Singly Linked List.
struct Student {
    int id = 0;
    QString name;
    int age = 0;
    float gpa = 0.0f;
    QString email;
    QString department;
    int year = 1;
    Student* next = nullptr;
};

#endif // STUDENT_H
