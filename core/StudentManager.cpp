#include "StudentManager.h"
#include <QFile>
#include <QTextStream>
#include <QRandomGenerator>
#include <QSet>
#include <QDateTime>
#include <algorithm>
#include <chrono>

StudentManager::StudentManager() : m_head(nullptr) {}
StudentManager::~StudentManager() { clear(); }

void StudentManager::clear() {
    while (m_head) {
        Student* old = m_head;
        m_head = m_head->next;
        delete old;
    }
}

int StudentManager::count() const {
    int total = 0;
    for (Student* p = m_head; p; p = p->next) ++total;
    return total;
}

bool StudentManager::idExists(int id, int exceptId) const {
    for (Student* p = m_head; p; p = p->next)
        if (p->id == id && p->id != exceptId) return true;
    return false;
}

bool StudentManager::addStudent(const Student& data, QString* error) {
    if (data.id <= 0) { if (error) *error = "ID must be a positive number."; return false; }
    if (idExists(data.id)) { if (error) *error = "A student with this ID already exists."; return false; }
    Student* node = new Student(data);
    node->next = nullptr;
    if (!m_head) m_head = node;
    else { Student* p = m_head; while (p->next) p = p->next; p->next = node; }
    return true;
}

bool StudentManager::updateStudent(int id, const Student& data, QString* error) {
    Student* p = findById(id);
    if (!p) { if (error) *error = "Student not found."; return false; }
    if (data.id <= 0) { if (error) *error = "ID must be a positive number."; return false; }
    if (idExists(data.id, id)) { if (error) *error = "Another student already uses this ID."; return false; }
    p->id = data.id; p->name = data.name; p->age = data.age; p->gpa = data.gpa;
    p->email = data.email; p->department = data.department; p->year = data.year;
    return true;
}

bool StudentManager::deleteStudent(int id, QString* error) {
    Student* current = m_head; Student* previous = nullptr;
    while (current && current->id != id) { previous = current; current = current->next; }
    if (!current) { if (error) *error = "Student not found."; return false; }
    if (previous) previous->next = current->next; else m_head = current->next;
    delete current;
    return true;
}

Student* StudentManager::findById(int id) const {
    for (Student* p = m_head; p; p = p->next) if (p->id == id) return p;
    return nullptr;
}

QVector<Student> StudentManager::allStudents() const {
    QVector<Student> result;
    for (Student* p = m_head; p; p = p->next) { Student copy = *p; copy.next = nullptr; result.append(copy); }
    return result;
}

QVector<Student> StudentManager::searchByPartialName(const QString& text) const {
    QVector<Student> result; const QString needle = text.trimmed();
    for (Student* p = m_head; p; p = p->next)
        if (p->name.contains(needle, Qt::CaseInsensitive)) { Student copy = *p; copy.next = nullptr; result.append(copy); }
    return result;
}

QVector<Student> StudentManager::searchByCriteria(float minGpa, float maxGpa, int minAge, int maxAge) const {
    QVector<Student> result;
    for (Student* p = m_head; p; p = p->next)
        if (p->gpa >= minGpa && p->gpa <= maxGpa && p->age >= minAge && p->age <= maxAge) { Student copy = *p; copy.next = nullptr; result.append(copy); }
    return result;
}
QVector<Student> StudentManager::filterStudents(float a, float b, int c, int d) const { return searchByCriteria(a,b,c,d); }

bool StudentManager::comesAfter(const Student* a, const Student* b, int criteria, bool ascending) {
    int cmp = 0;
    switch (criteria) {
    case 1: cmp = QString::compare(a->name, b->name, Qt::CaseInsensitive); break;
    case 2: cmp = (a->gpa > b->gpa) - (a->gpa < b->gpa); break;
    case 3: cmp = (a->age > b->age) - (a->age < b->age); break;
    case 4: cmp = (a->id > b->id) - (a->id < b->id); break;
    default: cmp = 0;
    }
    return ascending ? cmp > 0 : cmp < 0;
}

bool StudentManager::sortStudents(int criteria, bool ascending, QString* error) {
    if (criteria < 1 || criteria > 4) { if (error) *error = "Invalid sorting field."; return false; }
    if (!m_head || !m_head->next) return true;
    // Bubble sort by relinking nodes, preserving the linked-list implementation.
    bool swapped;
    do {
        swapped = false; Student** link = &m_head;
        while ((*link)->next) {
            Student* a = *link; Student* b = a->next;
            if (comesAfter(a, b, criteria, ascending)) {
                a->next = b->next; b->next = a; *link = b; swapped = true;
            }
            link = &((*link)->next);
        }
    } while (swapped);
    return true;
}

double StudentManager::measureSortingPerformance() {
    // Measures the same GPA-descending linked-list sort on the live list.
    const auto start = std::chrono::high_resolution_clock::now();
    sortStudents(2, false);
    const auto finish = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(finish - start).count();
}

bool StudentManager::generateTestCases(int amount, QString* error) {
    if (amount < 1 || amount > 100000) { if (error) *error = "Choose a number between 1 and 100000."; return false; }
    int added = 0, attempts = 0;
    while (added < amount && attempts < amount * 5) {
        ++attempts;
        Student s;
        s.id = QRandomGenerator::global()->bounded(1, 1000000);
        if (idExists(s.id)) continue;
        s.name = QString("Student %1").arg(s.id);
        s.age = QRandomGenerator::global()->bounded(18, 25);
        s.gpa = QRandomGenerator::global()->bounded(0, 401) / 100.0f;
        s.email = QString("student%1@example.com").arg(s.id);
        s.department = QString("Department %1").arg(QRandomGenerator::global()->bounded(1, 5));
        s.year = QRandomGenerator::global()->bounded(1, 6);
        if (addStudent(s)) ++added;
    }
    if (added == 0) { if (error) *error = "No test records could be generated."; return false; }
    if (added < amount && error) *error = QString("Generated %1 of %2 requested records because unique IDs were limited.").arg(added).arg(amount);
    return true;
}

bool StudentManager::saveToFile(const QString& path, QString* error) const {
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) { if (error) *error = file.errorString(); return false; }
    QTextStream out(&file);
    for (Student* p = m_head; p; p = p->next) {
        // Quote text fields and escape embedded quotation marks.
        auto q = [](QString s) { s.replace("\"", "\"\""); return QString("\"") + s + "\""; };
        out << p->id << ',' << q(p->name) << ',' << p->age << ',' << p->gpa << ','
            << q(p->email) << ',' << q(p->department) << ',' << p->year << '\n';
    }
    return true;
}

bool StudentManager::loadFromFile(const QString& path, QString* error) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) { if (error) *error = file.errorString(); return false; }
    QTextStream in(&file); QVector<Student> loaded; QSet<int> ids; int lineNo = 0;
    while (!in.atEnd()) {
        QString line = in.readLine(); ++lineNo; if (line.trimmed().isEmpty()) continue;
        // This parser supports quoted CSV fields, including commas and doubled quotes.
        QStringList fields; QString field; bool quoted = false;
        for (int i = 0; i < line.size(); ++i) {
            QChar ch = line[i];
            if (ch == '"') { if (quoted && i + 1 < line.size() && line[i+1] == '"') { field += '"'; ++i; } else quoted = !quoted; }
            else if (ch == ',' && !quoted) { fields << field; field.clear(); }
            else field += ch;
        }
        fields << field;
        bool okId=false, okAge=false, okGpa=false, okYear=false;
        if (fields.size() != 7) { if (error) *error = QString("Invalid CSV format at line %1.").arg(lineNo); return false; }
        Student s; s.id=fields[0].toInt(&okId); s.name=fields[1]; s.age=fields[2].toInt(&okAge);
        s.gpa=fields[3].toFloat(&okGpa); s.email=fields[4]; s.department=fields[5]; s.year=fields[6].toInt(&okYear);
        if (!okId || !okAge || !okGpa || !okYear || ids.contains(s.id)) { if (error) *error = QString("Invalid or duplicate student data at line %1.").arg(lineNo); return false; }
        ids.insert(s.id); loaded.append(s);
    }
    clear();
    // Keep file order in the linked list.
    for (const Student& s : loaded) { Student* node = new Student(s); node->next=nullptr; if (!m_head) m_head=node; else { Student* p=m_head; while(p->next) p=p->next; p->next=node; } }
    return true;
}
