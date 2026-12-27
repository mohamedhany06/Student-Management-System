#include "MainWindow.h"
#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QDateTime>
#include <QSet>
#include <QPainter>
#include <QPaintEvent>
#include <QFrame>
#include <QMenuBar>
#include <QStatusBar>
#include <QFileInfo>

namespace {
QDialog* makeStudentDialog(QWidget* parent, const QString& title, const Student* current, Student& result) {
    auto* dialog = new QDialog(parent); dialog->setWindowTitle(title); dialog->setMinimumWidth(420);
    auto* form = new QFormLayout(dialog);
    auto* id = new QSpinBox(dialog); id->setRange(1, 2147483647);
    auto* name = new QLineEdit(dialog); auto* age = new QSpinBox(dialog); age->setRange(1, 120);
    auto* gpa = new QDoubleSpinBox(dialog); gpa->setRange(0, 4); gpa->setDecimals(2); gpa->setSingleStep(0.1);
    auto* email = new QLineEdit(dialog); auto* department = new QLineEdit(dialog);
    auto* year = new QSpinBox(dialog); year->setRange(1, 10);
    if (current) { id->setValue(current->id); name->setText(current->name); age->setValue(current->age); gpa->setValue(current->gpa); email->setText(current->email); department->setText(current->department); year->setValue(current->year); }
    form->addRow("Student ID", id); form->addRow("Full name", name); form->addRow("Age", age);
    form->addRow("GPA (0 - 4)", gpa); form->addRow("Email", email); form->addRow("Department", department); form->addRow("Academic year", year);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, dialog); form->addRow(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, dialog, [=]() {
        if (name->text().trimmed().isEmpty() || email->text().trimmed().isEmpty() || department->text().trimmed().isEmpty()) {
            QMessageBox::warning(dialog, "Missing information", "Name, email and department are required."); return;
        }
        dialog->accept();
    });
    QObject::connect(buttons, &QDialogButtonBox::rejected, dialog, &QDialog::reject);
    if (dialog->exec() == QDialog::Accepted) {
        result.id=id->value(); result.name=name->text().trimmed(); result.age=age->value(); result.gpa=float(gpa->value());
        result.email=email->text().trimmed(); result.department=department->text().trimmed(); result.year=year->value(); return dialog;
    }
    delete dialog; return nullptr;
}

class SortBars : public QWidget {
public:
    explicit SortBars(const QVector<Student>& data, QWidget* parent=nullptr) : QWidget(parent), students(data) { setMinimumSize(520, 260); }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this); p.setRenderHint(QPainter::Antialiasing); p.fillRect(rect(), palette().base());
        if (students.isEmpty()) { p.drawText(rect(), Qt::AlignCenter, "No students to visualize"); return; }
        const int n=students.size(), gap=3, barW=qMax(3, (width()-30)/n-gap); const int maxW=width()-24;
        float maxGpa=0.01f; for (const auto& s: students) maxGpa=qMax(maxGpa,s.gpa);
        for (int i=0;i<n;++i) {
            int h=int((height()-48)*(students[i].gpa/maxGpa)); QRect r(12+i*(barW+gap),height()-28-h,barW,h);
            p.setPen(Qt::NoPen); p.setBrush(QColor(56,139,220)); p.drawRoundedRect(r,2,2);
        }
        p.setPen(palette().text().color()); p.drawText(12,18,"Students sorted by GPA (descending) — bar height represents GPA");
        Q_UNUSED(maxW);
    }
private: QVector<Student> students;
};

QWidget* statCard(const QString& title, QLabel*& value, QWidget* parent) {
    auto* card=new QFrame(parent); card->setObjectName("statCard"); auto* l=new QVBoxLayout(card);
    auto* t=new QLabel(title,card); t->setObjectName("muted"); value=new QLabel("0",card); value->setObjectName("statValue");
    l->addWidget(t); l->addWidget(value); return card;
}
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), table(nullptr), darkMode(false) {
    resize(1220, 760); setMinimumSize(950, 620); buildUi();
    QString error;
    if (QFileInfo::exists("data/students.csv")) manager.loadFromFile("data/students.csv", &error);
    else if (QFileInfo::exists("students.csv")) manager.loadFromFile("students.csv", &error);
    refreshTable(manager.allStudents()); refreshDashboard(); setTheme(false);
    statusBar()->showMessage("Ready — data is stored in a Singly Linked List", 5000);
}

void MainWindow::buildUi() {
    auto* central=new QWidget(this); setCentralWidget(central); auto* root=new QHBoxLayout(central); root->setContentsMargins(0,0,0,0); root->setSpacing(0);
    auto* sidebar=new QWidget(central); sidebar->setObjectName("sidebar"); sidebar->setFixedWidth(220); auto* side=new QVBoxLayout(sidebar); side->setContentsMargins(18,24,18,18); side->setSpacing(9);
    auto* brand=new QLabel("STUDENT\nMANAGEMENT",sidebar); brand->setObjectName("brand"); side->addWidget(brand); side->addSpacing(18);
    auto addNav=[&](const QString& text, auto callback) { auto* b=new QPushButton(text,sidebar); b->setObjectName("navButton"); b->setMinimumHeight(40); side->addWidget(b); connect(b,&QPushButton::clicked,this,callback); };
    addNav("▦   Dashboard", [this]{ showAll(); }); addNav("＋   Add student",[this]{addStudent();}); addNav("✎   Edit selected",[this]{editStudent();}); addNav("－   Delete selected",[this]{deleteStudent();});
    addNav("⌕   Search",[this]{searchStudents();}); addNav("⚑   Search by criteria",[this]{criteriaSearch(false);}); addNav("⇅   Sort students",[this]{sortStudents();}); addNav("▽   Filter students",[this]{criteriaSearch(true);});
    addNav("▥   Visualize sorting",[this]{visualizeSorting();}); addNav("◷   Sorting performance",[this]{measurePerformance();});
    side->addStretch(); addNav("⇧   Save to CSV",[this]{saveData();}); addNav("⇩   Load from CSV",[this]{loadData();}); addNav("⚙   Generate test cases",[this]{generateTestCases();});
    auto* themeButton=new QPushButton("◐   Toggle Light / Dark",sidebar); themeButton->setObjectName("themeButton"); themeButton->setMinimumHeight(40); side->addWidget(themeButton);
    connect(themeButton,&QPushButton::clicked,this,[this]{setTheme(!darkMode);}); root->addWidget(sidebar);

    auto* content=new QWidget(central); auto* main=new QVBoxLayout(content); main->setContentsMargins(28,24,28,20); main->setSpacing(16);
    auto* header=new QHBoxLayout(); auto* titleBox=new QVBoxLayout(); auto* title=new QLabel("Dashboard"); title->setObjectName("pageTitle"); auto* subtitle=new QLabel("Manage student records, search, sort and analyze your data."); subtitle->setObjectName("muted"); titleBox->addWidget(title); titleBox->addWidget(subtitle); header->addLayout(titleBox); header->addStretch();
    auto* addBtn=new QPushButton("＋  Add student"); addBtn->setObjectName("primaryButton"); addBtn->setMinimumHeight(40); connect(addBtn,&QPushButton::clicked,this,[this]{addStudent();}); header->addWidget(addBtn); main->addLayout(header);
    auto* stats=new QGridLayout(); stats->setSpacing(12); stats->addWidget(statCard("TOTAL STUDENTS",totalValue,content),0,0); stats->addWidget(statCard("AVERAGE GPA",averageValue,content),0,1); stats->addWidget(statCard("HIGHEST GPA",topValue,content),0,2); stats->addWidget(statCard("DEPARTMENTS",departmentValue,content),0,3); main->addLayout(stats);
    auto* tools=new QHBoxLayout(); searchEdit=new QLineEdit(content); searchEdit->setPlaceholderText("Search by student name or ID..."); searchEdit->setMinimumHeight(40); searchMode=new QComboBox(content); searchMode->addItems({"Name contains", "Exact ID"}); searchMode->setMinimumHeight(40); auto* searchBtn=new QPushButton("Search"); searchBtn->setMinimumHeight(40); auto* resetBtn=new QPushButton("Show all"); resetBtn->setMinimumHeight(40); tools->addWidget(searchEdit,1); tools->addWidget(searchMode); tools->addWidget(searchBtn); tools->addWidget(resetBtn); main->addLayout(tools);
    connect(searchBtn,&QPushButton::clicked,this,[this]{searchStudents();}); connect(searchEdit,&QLineEdit::returnPressed,this,[this]{searchStudents();}); connect(resetBtn,&QPushButton::clicked,this,[this]{showAll();});
    auto* tableTitle=new QHBoxLayout(); auto* label=new QLabel("Student records"); label->setObjectName("sectionTitle"); tableTitle->addWidget(label); tableTitle->addStretch(); statusLabel=new QLabel("0 records"); statusLabel->setObjectName("muted"); tableTitle->addWidget(statusLabel); main->addLayout(tableTitle);
    table=new QTableWidget(content); table->setColumnCount(7); table->setHorizontalHeaderLabels({"ID","Name","Age","GPA","Email","Department","Year"}); table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); table->verticalHeader()->setVisible(false); table->setSelectionBehavior(QAbstractItemView::SelectRows); table->setSelectionMode(QAbstractItemView::SingleSelection); table->setEditTriggers(QAbstractItemView::NoEditTriggers); table->setAlternatingRowColors(true); table->setShowGrid(false); table->setSortingEnabled(false); main->addWidget(table,1);
    auto* footer=new QHBoxLayout(); auto* hint=new QLabel("Tip: Double-click a student row to edit the record."); hint->setObjectName("muted"); footer->addWidget(hint); footer->addStretch(); main->addLayout(footer); root->addWidget(content,1);
    connect(table,&QTableWidget::cellDoubleClicked,this,[this](int,int){editStudent();});
}

void MainWindow::refreshTable(const QVector<Student>& students) {
    table->setRowCount(0);
    for (const Student& s: students) { int r=table->rowCount(); table->insertRow(r);
        QStringList values={QString::number(s.id),s.name,QString::number(s.age),QString::number(s.gpa,'f',2),s.email,s.department,QString::number(s.year)};
        for(int c=0;c<values.size();++c) { auto* item=new QTableWidgetItem(values[c]); if(c==0||c==2||c==3||c==6)item->setTextAlignment(Qt::AlignCenter); table->setItem(r,c,item); }
    }
    statusLabel->setText(QString("%1 record(s) shown").arg(students.size()));
}
void MainWindow::refreshDashboard() {
    auto data=manager.allStudents(); double sum=0; float high=0; QSet<QString> deps;
    for(const auto& s:data){sum+=s.gpa;high=qMax(high,s.gpa);deps.insert(s.department);}
    totalValue->setText(QString::number(data.size())); averageValue->setText(data.isEmpty()?"—":QString::number(sum/data.size(),'f',2)); topValue->setText(data.isEmpty()?"—":QString::number(high,'f',2)); departmentValue->setText(QString::number(deps.size()));
}
void MainWindow::showAll(){refreshTable(manager.allStudents());refreshDashboard();setStatus("Showing all students.");}
void MainWindow::setStatus(const QString& m){statusBar()->showMessage(m,6000);}

void MainWindow::addStudent(){Student s; QDialog* d=makeStudentDialog(this,"Add student",nullptr,s); if(!d)return; delete d; QString e; if(!manager.addStudent(s,&e)){QMessageBox::warning(this,"Cannot add student",e);return;} showAll();setStatus("Student added successfully.");}
void MainWindow::editStudent(){int row=table->currentRow(); if(row<0){QMessageBox::information(this,"Select a student","Select a student row first.");return;} int oldId=table->item(row,0)->text().toInt(); Student* current=manager.findById(oldId); if(!current)return; Student edited=*current; edited.next=nullptr; QDialog* d=makeStudentDialog(this,"Update student",current,edited);if(!d)return;delete d;QString e;if(!manager.updateStudent(oldId,edited,&e)){QMessageBox::warning(this,"Cannot update student",e);return;}showAll();setStatus("Student updated successfully.");}
void MainWindow::deleteStudent(){int row=table->currentRow();if(row<0){QMessageBox::information(this,"Select a student","Select a student row first.");return;}int id=table->item(row,0)->text().toInt();QString name=table->item(row,1)->text();if(QMessageBox::question(this,"Confirm deletion",QString("Delete %1 (ID %2)?").arg(name).arg(id))!=QMessageBox::Yes)return;QString e;if(!manager.deleteStudent(id,&e))QMessageBox::warning(this,"Delete failed",e);else{showAll();setStatus("Student deleted.");}}
void MainWindow::searchStudents(){QString term=searchEdit->text().trimmed();if(term.isEmpty()){showAll();return;}if(searchMode->currentIndex()==0)refreshTable(manager.searchByPartialName(term));else{bool ok=false;int id=term.toInt(&ok);Student* s=ok?manager.findById(id):nullptr;QVector<Student> found;if(s){Student c=*s;c.next=nullptr;found.append(c);}refreshTable(found);}setStatus(QString("Search completed for '%1'.").arg(term));}
void MainWindow::criteriaSearch(bool filterOnly){QDialog d(this);d.setWindowTitle(filterOnly?"Filter students":"Search students by criteria");QFormLayout f(&d);auto* minG=new QDoubleSpinBox(&d);auto* maxG=new QDoubleSpinBox(&d);minG->setRange(0,4);maxG->setRange(0,4);minG->setValue(0);maxG->setValue(4);maxG->setDecimals(2);minG->setDecimals(2);auto* minA=new QSpinBox(&d);auto* maxA=new QSpinBox(&d);minA->setRange(1,120);maxA->setRange(1,120);minA->setValue(18);maxA->setValue(120);f.addRow("Minimum GPA",minG);f.addRow("Maximum GPA",maxG);f.addRow("Minimum age",minA);f.addRow("Maximum age",maxA);QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&d);f.addRow(&buttons);connect(&buttons,&QDialogButtonBox::accepted,&d,&QDialog::accept);connect(&buttons,&QDialogButtonBox::rejected,&d,&QDialog::reject);if(d.exec()!=QDialog::Accepted)return;if(minG->value()>maxG->value()||minA->value()>maxA->value()){QMessageBox::warning(this,"Invalid range","Minimum values must not exceed maximum values.");return;}refreshTable(filterOnly?manager.filterStudents(minG->value(),maxG->value(),minA->value(),maxA->value()):manager.searchByCriteria(minG->value(),maxG->value(),minA->value(),maxA->value()));setStatus(filterOnly?"Student filter applied.":"Criteria search completed.");}
void MainWindow::sortStudents(){QStringList fields={"Name","GPA","Age","ID"};bool ok=false;QString field=QInputDialog::getItem(this,"Sort students","Sort by:",fields,1,false,&ok);if(!ok)return;QStringList orders={"Ascending","Descending"};QString order=QInputDialog::getItem(this,"Sort order","Order:",orders,0,false,&ok);if(!ok)return;QString e;if(!manager.sortStudents(fields.indexOf(field)+1,order=="Ascending",&e)){QMessageBox::warning(this,"Sort failed",e);return;}showAll();setStatus(QString("Sorted by %1 (%2).").arg(field,order));}
void MainWindow::visualizeSorting(){QString e;manager.sortStudents(2,false,&e);refreshTable(manager.allStudents());auto* dialog=new QDialog(this);dialog->setAttribute(Qt::WA_DeleteOnClose);dialog->setWindowTitle("Sorting visualization");dialog->resize(720,380);auto* l=new QVBoxLayout(dialog);auto* info=new QLabel("Linked-list bubble sort — students are ordered by GPA, highest first.",dialog);l->addWidget(info);l->addWidget(new SortBars(manager.allStudents(),dialog),1);auto* close=new QPushButton("Close",dialog);connect(close,&QPushButton::clicked,dialog,&QDialog::accept);l->addWidget(close);dialog->exec();}
void MainWindow::measurePerformance(){double ms=manager.measureSortingPerformance();showAll();QMessageBox::information(this,"Sorting performance",QString("Bubble sort by GPA (descending) completed.\nStudents: %1\nElapsed time: %2 ms").arg(manager.count()).arg(ms,0,'f',4));}
void MainWindow::saveData(){QString path=QFileDialog::getSaveFileName(this,"Save student data", "students.csv","CSV files (*.csv)");if(path.isEmpty())return;QString e;if(!manager.saveToFile(path,&e)){QMessageBox::critical(this,"Save failed",e);return;}setStatus("Student data saved to "+path);QMessageBox::information(this,"Saved","Student data saved successfully.");}
void MainWindow::loadData(){QString path=QFileDialog::getOpenFileName(this,"Load student data",QString(),"CSV files (*.csv);;All files (*.*)");if(path.isEmpty())return;if(QMessageBox::question(this,"Replace current data","Loading a file replaces the current student list. Continue?")!=QMessageBox::Yes)return;QString e;if(!manager.loadFromFile(path,&e)){QMessageBox::critical(this,"Load failed",e);return;}showAll();setStatus("Student data loaded.");}
void MainWindow::generateTestCases(){bool ok=false;int n=QInputDialog::getInt(this,"Generate test cases","Number of students to generate:",100,1,100000,1,&ok);if(!ok)return;QString e;if(!manager.generateTestCases(n,&e)){QMessageBox::warning(this,"Generation failed",e);return;}showAll();if(!e.isEmpty())QMessageBox::information(this,"Generation result",e);else setStatus(QString("Generated %1 test records.").arg(n));}

void MainWindow::setTheme(bool dark){darkMode=dark; if(dark){qApp->setStyleSheet(R"(
QWidget{background:#111827;color:#e5e7eb;font-family:'Segoe UI';font-size:10pt;}#sidebar{background:#0b1220;}#brand{font-size:17pt;font-weight:800;color:#60a5fa;}#navButton,#themeButton{background:transparent;border:0;border-radius:8px;text-align:left;padding:9px 12px;color:#cbd5e1;}#navButton:hover,#themeButton:hover{background:#1f2a3d;color:white;}#pageTitle{font-size:23pt;font-weight:700;color:#f9fafb;}#muted{color:#9ca3af;}#statCard{background:#1f2937;border:1px solid #374151;border-radius:12px;}#statValue{font-size:22pt;font-weight:700;color:#60a5fa;}#sectionTitle{font-size:14pt;font-weight:700;}QLineEdit,QComboBox,QSpinBox,QDoubleSpinBox{background:#1f2937;border:1px solid #374151;border-radius:7px;padding:8px;}QPushButton{background:#263449;border:1px solid #3b4b62;border-radius:7px;padding:8px 14px;}QPushButton:hover{background:#334967;}#primaryButton{background:#2563eb;border:0;color:white;font-weight:700;padding:9px 16px;}QTableWidget{background:#172033;alternate-background-color:#1b273b;border:1px solid #374151;border-radius:9px;gridline-color:#374151;}QHeaderView::section{background:#263449;color:#e5e7eb;padding:10px;border:0;font-weight:700;}QTableWidget::item{padding:7px;}QTableWidget::item:selected{background:#1d4ed8;}QDialog{background:#111827;}QMenuBar,QMenu{background:#1f2937;color:#e5e7eb;}
)");}else{qApp->setStyleSheet(R"(
QWidget{background:#f5f7fb;color:#172033;font-family:'Segoe UI';font-size:10pt;}#sidebar{background:#ffffff;border-right:1px solid #e5eaf2;}#brand{font-size:17pt;font-weight:800;color:#2563eb;}#navButton,#themeButton{background:transparent;border:0;border-radius:8px;text-align:left;padding:9px 12px;color:#475569;}#navButton:hover,#themeButton:hover{background:#eaf1ff;color:#1d4ed8;}#pageTitle{font-size:23pt;font-weight:700;color:#111827;}#muted{color:#64748b;}#statCard{background:#ffffff;border:1px solid #e5eaf2;border-radius:12px;}#statValue{font-size:22pt;font-weight:700;color:#2563eb;}#sectionTitle{font-size:14pt;font-weight:700;}QLineEdit,QComboBox,QSpinBox,QDoubleSpinBox{background:#ffffff;border:1px solid #d8e0eb;border-radius:7px;padding:8px;}QPushButton{background:#ffffff;border:1px solid #d8e0eb;border-radius:7px;padding:8px 14px;}QPushButton:hover{background:#edf3ff;}#primaryButton{background:#2563eb;border:0;color:white;font-weight:700;padding:9px 16px;}QTableWidget{background:#ffffff;alternate-background-color:#f8faff;border:1px solid #e5eaf2;border-radius:9px;gridline-color:#edf0f5;}QHeaderView::section{background:#edf2f9;color:#334155;padding:10px;border:0;font-weight:700;}QTableWidget::item{padding:7px;}QTableWidget::item:selected{background:#dbeafe;color:#1e3a8a;}QDialog{background:#f5f7fb;}QMenuBar,QMenu{background:#ffffff;color:#172033;}
)");}}
